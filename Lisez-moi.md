# Rich Presence Discord pour GTA VI

Module Windows x64 pour Vodka avec VISE. Il affiche **Grand Theft Auto VI**, le temps de jeu, deux visuels officiels de Rockstar et **Developped By Ducratif** sur le profil Discord.

## Installation

1. Installe VISE si Vodka ne le charge pas déjà. [Versions de VISE](https://github.com/letilav0/VISE/releases/latest)
2. Copie le dossier `plugins` du ZIP dans le dossier qui contient `vodka.exe`. Le fichier final doit se trouver dans `plugins\DucratifDiscord.asi`.
3. Ouvre l’application Discord sur PC et lance GTA VI depuis Vodka. Si le jeu tournait pendant l’installation, le module se charge au prochain lancement.

L’identifiant Discord est intégré. Le module se connecte automatiquement si Discord est ouvert après le jeu. La présence s’efface à la fermeture du jeu.

Si l’activité est masquée, vérifie le partage d’activité dans les paramètres de confidentialité de Discord. Pour retirer le module, ferme GTA VI puis supprime `plugins\DucratifDiscord.asi`.

Les deux visuels carrés sont fournis en 2160 × 2160 par la [galerie officielle Rockstar Games](https://www.rockstargames.com/VI/media/artwork-wallpapers). Discord les redimensionne selon la taille de l’activité sur le profil. [Documentation de l’activité Discord](https://docs.discord.com/developers/discord-social-sdk/development-guides/setting-rich-presence).
