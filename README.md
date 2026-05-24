# UAZ Military Loot

Server-side DayZ mod that adds a small military loot table back to UAZ-style vehicles when they initialize empty.

## What it targets

The script matches vehicle class names containing or equal to:

- `UAZ`
- `ExpansionUAZ`
- `ExpansionUAZCargo`
- `ExpansionUAZCargoCover`
- `ExpansionUAZOpen`
- `ExpansionUAZRoofless`
- `Offroad_02`

Edit `scripts/4_World/UAZMilitaryLoot/UAZMilitaryLootManager.c` if your server uses different UAZ class names.

## How it works

`CarScript.EEInit()` runs on the server, checks whether the vehicle is a UAZ target, and adds randomized military cargo only if the vehicle cargo is empty. This keeps persistent vehicles that already have player cargo from being refilled on every restart.

## Packing

Pack this folder as a DayZ mod with Addon Builder or your preferred PBO tool:

1. Use this repository folder as the mod source.
2. Pack `config.cpp` and `scripts/` into a PBO named `UAZMilitaryLoot.pbo`.
3. Keep `$PBOPREFIX$` in the packed PBO so `UAZMilitaryLoot/scripts/4_World` resolves correctly.
4. Place the PBO under `@UAZMilitaryLoot/Addons/`.
5. Load `@UAZMilitaryLoot` on the server.

Clients usually do not need this mod if your server allows server-side script mods, but signed deployment is recommended for public servers.

## Launch without editing the server directory

Run `launch_dayz_server_with_uaz_loot.bat`.

The batch file:

- Uses `C:\Program Files (x86)\Steam\steamapps\common\DayZServer` as the DayZ Server Steam install.
- Builds or uses `@UAZMilitaryLoot\Addons\UAZMilitaryLoot.pbo` in this workspace.
- Uses DayZ Tools `FileBank.exe` as the preferred command-line PBO packer.
- Launches `DayZServer_x64.exe` with `-serverMod` pointing to this workspace mod folder.
- Writes server profiles/logs to this workspace under `profiles`.
- If DayZ Tools is missing, offers to open Steam directly to the DayZ Tools install page.

If your Steam install is somewhere else, edit `SERVER_DIR` at the top of the `.bat`.

DayZ still requires the mod to be packed as a `.pbo`; the loose source files in this repository are not enough for the server to load the mod.
