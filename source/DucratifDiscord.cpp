#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <regex>
#include <string>
#include <vector>

namespace {
constexpr char appId[] = "1587583300690780243";
constexpr char officialCover[] =
    "https://www.rockstargames.com/VI/_next/static/media/Official_Cover_Art_square.10.vgeiw52wkr.jpg";
constexpr char officialBeach[] =
    "https://www.rockstargames.com/VI/_next/static/media/Jason_Lucia_Beach_With_Logos_square.0vwkmzh7x-kg4.jpg";
constexpr DWORD frameLimit = 64 * 1024;
constexpr DWORD ioTimeout = 5000;

enum class Opcode : uint32_t { Handshake, Frame, Close, Ping, Pong };
struct Header { Opcode opcode; uint32_t length; };
static_assert(sizeof(Header) == 8);

struct Handle {
    HANDLE value;
    explicit Handle(HANDLE handle) : value(handle) {}
    ~Handle() { if (value && value != INVALID_HANDLE_VALUE) CloseHandle(value); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    explicit operator bool() const { return value && value != INVALID_HANDLE_VALUE; }
};

HANDLE OpenDiscordPipe() {
    for (int i = 0; i < 10; ++i) {
        std::wstring name = L"\\\\.\\pipe\\discord-ipc-" + std::to_wstring(i);
        HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
            nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED | SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
        if (pipe != INVALID_HANDLE_VALUE) return pipe;
    }
    return INVALID_HANDLE_VALUE;
}

bool Transfer(HANDLE pipe, void* data, DWORD size, bool write) {
    const Handle event(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!event) return false;
    auto* bytes = static_cast<char*>(data);
    const auto deadline = GetTickCount64() + ioTimeout;
    while (size != 0) {
        OVERLAPPED operation{};
        operation.hEvent = event.value;
        ResetEvent(event.value);
        DWORD count = 0;
        BOOL completed = write ? WriteFile(pipe, bytes, size, &count, &operation)
                               : ReadFile(pipe, bytes, size, &count, &operation);
        if (!completed) {
            if (GetLastError() != ERROR_IO_PENDING) return false;
            const auto now = GetTickCount64();
            if (now >= deadline || WaitForSingleObject(event.value, static_cast<DWORD>(deadline - now)) != WAIT_OBJECT_0) {
                CancelIoEx(pipe, &operation);
                GetOverlappedResult(pipe, &operation, &count, TRUE);
                return false;
            }
            if (!GetOverlappedResult(pipe, &operation, &count, FALSE)) return false;
        }
        if (count == 0 || (write && count != size)) return false;
        bytes += count;
        size -= count;
    }
    return true;
}

bool Send(HANDLE pipe, Opcode opcode, const std::string& body) {
    const Header header{opcode, static_cast<uint32_t>(body.size())};
    std::vector<char> frame(sizeof header + body.size());
    std::memcpy(frame.data(), &header, sizeof header);
    std::memcpy(frame.data() + sizeof header, body.data(), body.size());
    return Transfer(pipe, frame.data(), static_cast<DWORD>(frame.size()), true);
}

bool Receive(HANDLE pipe, Header& header, std::string& body) {
    if (!Transfer(pipe, &header, sizeof header, false) || header.length > frameLimit) return false;
    body.resize(header.length);
    return body.empty() || Transfer(pipe, body.data(), header.length, false);
}

// Only extract fixed protocol fields. READY's user data is not recorded.
std::string Field(const std::string& json, const char* field) {
    std::regex pattern(std::string("\"") + field + "\"\\s*:\\s*\"([^\"\\\\]*)\"");
    std::smatch match;
    return std::regex_search(json, match, pattern) ? match[1].str() : std::string();
}

enum class Result { Success, Disconnected, Rejected };

Result AwaitReply(HANDLE pipe, const std::string& nonce, std::string& reply) {
    for (int i = 0; i < 8; ++i) {
        Header header{};
        if (!Receive(pipe, header, reply)) return Result::Disconnected;
        if (header.opcode == Opcode::Ping && !Send(pipe, Opcode::Pong, reply)) return Result::Disconnected;
        if (header.opcode == Opcode::Close) return Result::Rejected;
        if (header.opcode != Opcode::Frame) continue;
        auto event = Field(reply, "evt");
        if (nonce.empty() && event == "READY") return Result::Success;
        if (!nonce.empty() && Field(reply, "nonce") == nonce) {
            return event != "ERROR" && Field(reply, "cmd") == "SET_ACTIVITY"
                ? Result::Success : Result::Rejected;
        }
    }
    return Result::Disconnected;
}

std::string Activity(DWORD pid, std::time_t start, const std::string& nonce, bool clear = false) {
    std::string json = "{\"cmd\":\"SET_ACTIVITY\",\"nonce\":\"" + nonce +
        "\",\"args\":{\"pid\":" + std::to_string(pid) + ",\"activity\":";
    if (clear) return json + "null}}";
    return json + "{\"type\":0,\"name\":\"Grand Theft Auto VI\","
        "\"details\":\"Grand Theft Auto VI\",\"state\":\"Developped By Ducratif\","
        "\"timestamps\":{\"start\":" + std::to_string(start) + "},"
        "\"assets\":{\"large_image\":\"" + officialCover +
        "\",\"large_text\":\"Grand Theft Auto VI - Jaquette officielle\",\"small_image\":\"" + officialBeach +
        "\",\"small_text\":\"Jason et Lucia - Rockstar Games\"}}}}";
}

Result Publish(HANDLE pipe, DWORD pid, std::time_t start, std::string& reply) {
    std::string hello = std::string("{\"v\":1,\"client_id\":\"") + appId + "\"}";
    if (!Send(pipe, Opcode::Handshake, hello)) return Result::Disconnected;
    Result ready = AwaitReply(pipe, "", reply);
    if (ready != Result::Success) return ready;
    std::string nonce = std::to_string(GetTickCount64());
    if (!Send(pipe, Opcode::Frame, Activity(pid, start, nonce))) return Result::Disconnected;
    return AwaitReply(pipe, nonce, reply);
}

void KeepAlive(HANDLE pipe) {
    while (true) {
        DWORD pending = 0;
        if (!PeekNamedPipe(pipe, nullptr, 0, nullptr, &pending, nullptr)) return;
        if (pending >= sizeof(Header)) {
            Header header{};
            std::string body;
            if (!Receive(pipe, header, body) || header.opcode == Opcode::Close) return;
            if (header.opcode == Opcode::Ping && !Send(pipe, Opcode::Pong, body)) return;
        } else {
            Sleep(750);
        }
    }
}

#ifndef DUCRATIF_PROBE
DWORD WINAPI DiscordWorker(LPVOID) {
    const auto started = std::time(nullptr);
    const DWORD pid = GetCurrentProcessId();
    while (true) {
        DWORD retry = 5000;
        try {
            const Handle pipe(OpenDiscordPipe());
            if (pipe) {
                std::string reply;
                Result result = Publish(pipe.value, pid, started, reply);
                if (result == Result::Success) KeepAlive(pipe.value);
                else if (result == Result::Rejected) retry = 30000;
            }
        } catch (const std::exception&) {
            retry = 30000;
        }
        Sleep(retry);
    }
}
#endif
}

#ifdef DUCRATIF_PROBE
int main() {
    const Handle pipe(OpenDiscordPipe());
    if (!pipe) {
        std::puts("Discord IPC unavailable.");
        return 2;
    }
    std::string reply;
    const auto started = std::time(nullptr);
    DWORD pid = GetCurrentProcessId();
    Result result = Publish(pipe.value, pid, started, reply);
    if (result != Result::Success) {
        std::printf("Discord publish result %d. Error: %s\n", static_cast<int>(result), Field(reply, "message").c_str());
        return 3;
    }
    std::printf("Discord accepted SET_ACTIVITY. Details: %s. State: %s. Large: %s. Small: %s.\n",
        Field(reply, "details").c_str(), Field(reply, "state").c_str(), Field(reply, "large_image").c_str(),
        Field(reply, "small_image").c_str());
    if (!Send(pipe.value, Opcode::Frame, Activity(pid, started, "clear-probe", true)) ||
        AwaitReply(pipe.value, "clear-probe", reply) != Result::Success) return 4;
    std::puts("Discord accepted removal of the test activity.");
    return 0;
}
#else
BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        // VISE keeps ASIs loaded for the life of the game. All IPC runs off its main thread.
        const Handle worker(CreateThread(nullptr, 0, DiscordWorker, nullptr, 0, nullptr));
        if (!worker) return FALSE;
    }
    return TRUE;
}
#endif
