Hello!

Mingus Launcher is a passion project of mine to create a Minecraft launcher. My goals are to understand what happens behind the sceens in the Minecraft launcher, how programs use external API's to execute actions, how to create a graphical interface using C++, and how HTTPS and JSON are implemented in C++.

My goals are to create an application that can launch vanilla(normal) minecraft, and minecraft with mods that can be swapped in and out in an dedicated interface.

Resources:
- https://ryanccn.dev/posts/inside-a-minecraft-launcher/ (slightly outdated)
- https://github.com/impliedgg/guides/blob/main/minecraft_oauth2_guide.md
- https://gist.github.com/skyrising/95a8e6a7287634e097ecafa2f21c240f (has list of Minecraft Meta URLs)
- minecraft.wiki pages:
  - https://minecraft.wiki/w/Minecraft_Wiki:Projects/wiki.vg_merge/Game_files
  - https://minecraft.wiki/w/Microsoft_authentication
  - https://minecraft.wiki/w/Client.json
  - https://minecraft.wiki/w/.minecraft
  - https://minecraft.wiki/w/Mojang_API
  - https://minecraft.wiki/w/Java_Edition_client_command_line_arguments

Libraries used:

Nlohmann JSON
- License: https://json.nlohmann.me/home/license/

CPR
- License: https://github.com/libcpr/cpr?tab=License-1-ov-file
