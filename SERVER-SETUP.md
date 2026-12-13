# Local Server Setup

Inspected: 2026-11-05. Inspection was read-only outside this project. No account credentials are recorded here.

## Confirmed local findings

| Item | Finding | Evidence |
| --- | --- | --- |
| Client | `C:\Users\baxte\Downloads\ChromieCraft_3.3.5a` | User-provided path and local inspection |
| Client version | 3.3.5 build 12340 | `Wow.exe` file version |
| Client addons | Only Blizzard-named addon folders found | `Interface\AddOns` directory listing; not an exhaustive client modification audit |
| Server | `C:\Users\baxte\Downloads\DrePack` | User-provided path and local inspection |
| Core revision | Startup log reports `f42434df1cd5`, Playerbot branch, 2026-03-20 | `logs\Server.log`; not independently verified against a source checkout |
| Binary configuration | Win64, RelWithDebInfo, Static | Startup log |
| World database version | ACDB 335.15-dev | Startup log |
| Playerbots | Enabled; random bot autologin enabled | `configs\modules\playerbots.conf` |
| Configured random bot population | Minimum 99, maximum 199 | Playerbot config; actual runtime population not measured |
| Ordinary random chatter/emotes | `RandomBotTalk = 0`, `RandomBotEmote = 0` | Playerbot config |
| Other chatter | Guild feedback enabled; greeting and dungeon suggestions disabled | Playerbot config; runtime behavior not tested |
| Ollama chat | Installed module configuration, disabled | `OllamaChat.Enable = 0` |
| Game State API | Installed module configuration, disabled | `GameStateAPI.Enable = 0` |
| Eluna | No evidence found | No matching configuration/scripts, startup references, or searched executable strings; absence is not a full binary audit |
| Source checkout | Not found inside the repack | Installation file discovery |
| Processes | No worldserver, authserver, mysqld, or Wow process returned during inspection | Process-name query |
| Development tools | Git and Python available; Visual Studio Build Tools 2026 includes MSVC 14.51, CMake, and Ninja | `vswhere` component query and file discovery; CMake/compiler are not on the ordinary shell PATH. Core/toolchain compatibility and external dependencies remain to be checked |

The included README compilation dates disagree with each other and predate the startup log revision. Use the startup log as the current revision evidence until the executable/source pairing can be verified. The exact mod-playerbots commit is unknown.

## Initial observer choice

Use a normal logged-in GM character standing near two same-faction real playerbots. Center discovery on the character's server position. Start at ground level in a quiet area, with the standard client camera and speech bubbles enabled. Remote cameras and spectator modules are unnecessary for this test.

The account has GM access according to the user. The designated observer character is `jerb` (confirmed by the user). Faction, level, and position have not been established.

## Implementation implications

This is a precompiled static repack. A new C++ module cannot be installed by copying its source into the repack. No supported Lua loading path has been established either.

Recommended next engineering step: prepare a separate source-based AzerothCore Playerbot build with the compatibility module. Establish a compatible core/playerbot revision pair and required Windows build dependencies first. Use an isolated test deployment/database configuration; do not run a new core against the existing databases during initial validation.

The existing repack can establish normal bot behavior and client settings, but it does not yet provide a verified extension path for our timed conversation test. Built-in chat commands are not assumed to satisfy the module acceptance criteria.

## Remaining user participation

- Start the existing server using its normal workflow and log in to the intended GM character when an in-game check is needed.
- Report whether the overhead bubbles and animations look correct during the eventual compatibility exchange, unless computer-use inspection is used.
- Handle administrator/installer prompts if required by the Windows build tools setup.

No further technical setup knowledge is needed from the user at this stage. Server files and configs were not changed, services were not started, and no live compatibility test has been claimed.
