<h1 align="center">🎮 Rich Presence Discord pour GTA VI</h1>

<p align="center"><strong>Affiche ta session GTA VI sur ton profil Discord</strong></p>

<p align="center">
  <kbd>Windows x64</kbd> · <kbd>Vodka + VISE</kbd> · <kbd>Discord Desktop</kbd>
</p>

<p align="center">
  <a href="#installation">Installation</a> ·
  <a href="#dépannage">Dépannage</a> ·
  <a href="#sources-et-compilation">Sources</a> ·
  <a href="https://discord.gg/sWcw9Gtd36"><strong>Discord DucraDev</strong></a>
</p>

---

Lance GTA VI depuis Vodka avec Discord ouvert sur PC. Le module affiche le jeu, le temps écoulé depuis le lancement et deux visuels carrés officiels de Rockstar. Le texte **Developped By Ducratif** apparaît sur la carte d’activité.

| 🎮 Activité | ⏱️ Durée de jeu | 🌴 Visuels |
| --- | --- | --- |
| **Grand Theft Auto VI** et la signature de Ducratif | Chronomètre depuis le lancement du jeu | Jaquette officielle en grand, Jason et Lucia en petite icône |

## Compatibilité

| Élément | Configuration |
| --- | --- |
| Jeu | GTA VI **1.0.2.1**, configuration testée avec Vodka |
| Système | Windows x64 |
| Chargeur | VISE, avec chargement des modules `.asi` |
| Discord | Application Discord de bureau ouverte et connectée |

**L’identifiant Discord est déjà intégré.** Les joueurs peuvent installer le module tel quel. L’activité se connecte automatiquement si Discord est lancé après GTA et disparaît de l’activité en cours à la fermeture du jeu.

## Installation

> [!IMPORTANT]
> Installe le module dans le dossier `plugins` situé à côté de **`vodka.exe`**. Ferme complètement GTA VI avant de remplacer ou d’ajouter le fichier.

1. Installe VISE si Vodka ne le charge pas déjà. [Télécharger VISE](https://github.com/letilav0/VISE/releases)
2. Extrais **`Discord-Rich-Presence-Ducratif.zip`**. Copie son dossier `plugins` dans le dossier de Vodka et accepte la fusion des dossiers.
3. Ouvre **Discord sur PC**, puis lance **GTA VI depuis Vodka**.
4. Ouvre ta carte de profil Discord pour voir l’activité **Grand Theft Auto VI**.

```text
D:\vodka\
├── vodka.exe
└── plugins\
    └── DucratifDiscord.asi
```

`D:\vodka` est un exemple. Utilise le dossier qui contient ton propre `vodka.exe`. Le Rich Presence est un module autonome. Tu peux l’utiliser avec le GPS Personnel ou séparément.

## Visuels

- **Grande image** · Jaquette officielle de GTA VI.
- **Petite icône** · Visuel « Jason and Lucia Beach (With Logos) ».

Les deux images utilisent des liens Rockstar en **2160 × 2160**. Discord les redimensionne selon l’endroit où la carte est affichée. [Galerie officielle Rockstar Games](https://www.rockstargames.com/VI/media/artwork-wallpapers)

## Dépannage

| Symptôme | Vérification |
| --- | --- |
| GTA était ouvert pendant l’installation | Quitte complètement le jeu et relance-le depuis Vodka pour que VISE charge le module. |
| L’activité n’apparaît pas | Vérifie que le fichier est dans `plugins\DucratifDiscord.asi` et que Discord Desktop est ouvert sur le même PC. |
| Mes amis ne voient pas l’activité | Vérifie le partage d’activité dans les paramètres de confidentialité de Discord, ainsi que l’audience choisie. |
| Discord affiche seulement le nom du jeu | Ouvre la carte de profil pour voir la présence enrichie. La liste des membres et le profil peuvent afficher des informations différentes. |
| Les images mettent du temps à s’afficher | Vérifie la connexion. Les visuels sont chargés par Discord à partir des liens de la galerie Rockstar. |

Voir le détail des réglages et de l’audience dans l’[aide Discord sur le partage d’activité](https://support.discord.com/hc/en-us/articles/7931156448919-Activity-Sharing-on-Discord-FAQ).

Si le problème persiste, indique ton build de GTA VI, ta version de VISE et le chemin où tu as placé le fichier. [Demander de l’aide sur Discord DucraDev](https://discord.gg/sWcw9Gtd36)

## Mise à jour et désinstallation

- **Mettre à jour** · Ferme GTA VI, remplace `plugins\DucratifDiscord.asi` par celui de la nouvelle archive, puis relance le jeu.
- **Désinstaller** · Ferme GTA VI et retire `plugins\DucratifDiscord.asi` du dossier Vodka.

## Sources et compilation

| Fichier | Utilité |
| --- | --- |
| [`plugins/DucratifDiscord.asi`](plugins/DucratifDiscord.asi) | Module x64 prêt à installer. |
| [`source/DucratifDiscord.cpp`](source/DucratifDiscord.cpp) | Code C++ de la connexion locale et de la carte d’activité. |
| [`Lisez-moi.md`](Lisez-moi.md) | Guide d’installation rapide. |

VISE charge le module au démarrage du jeu. Le module ouvre une connexion locale avec le client Discord via un canal nommé Windows et publie l’activité avec la commande `SET_ACTIVITY`. En cas de perte de connexion, il réessaie sans interrompre le jeu. Les informations envoyées pour l’activité sont le nom du jeu, le texte de présence, l’heure de démarrage et les liens d’images.

<details>
<summary>Recompiler ou tester le module sous Windows</summary>

Installe les outils de compilation de **Visual Studio 2022** avec C++ et le SDK Windows. Depuis la racine du dépôt, ouvre une **Invite de commandes des outils natifs x64 pour VS 2022** et lance cette commande.

```bat
cl /nologo /std:c++17 /EHsc /O2 /MT /W4 /LD source\DucratifDiscord.cpp /link /OUT:plugins\DucratifDiscord.asi
```

Le même fichier source contient un mode de test. Avec le client Discord de bureau ouvert, les commandes ci-dessous publient brièvement l’activité de test, vérifient la réponse de Discord puis la retirent.

```bat
cl /nologo /std:c++17 /EHsc /O2 /MT /W4 /DDUCRATIF_PROBE source\DucratifDiscord.cpp /Fe:DiscordProbe.exe
DiscordProbe.exe
```

Le fichier à distribuer aux joueurs est `plugins\DucratifDiscord.asi`.

</details>

## Crédits

**© by Ducratif** · Discord `ducratifoff` · [YouTube @DucraDev](https://www.youtube.com/@DucraDev)

Projet communautaire indépendant. Visuels officiels de Rockstar Games. [Documentation Rich Presence](https://docs.discord.com/developers/discord-social-sdk/development-guides/setting-rich-presence) · [Documentation Discord RPC](https://docs.discord.com/developers/topics/rpc) · [VISE](https://github.com/letilav0/VISE)
