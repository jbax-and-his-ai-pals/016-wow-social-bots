# Ambient Bot Storytelling

An observer-driven ambient dialogue module for AzerothCore 3.3.5a with mod-playerbots.
The initial scope adds stories to existing bot activity; social simulation is deferred.

- [Roadmap](ROADMAP.md)
- [Milestone 0 acceptance checklist](MILESTONE-0.md)
- [Local server findings](SERVER-SETUP.md)
- [Module and in-game commands](modules/mod-ambient-bot-stories/README.md)
- [Pinned source inputs](build-inputs.json)

Authored code lives under `modules/`. Downloaded upstream source, dependencies, and build outputs
live under `.local/` and are ignored. The development build is separate from the installed DrePack.

## Reproducing the development build

Use the repositories and exact commits in `build-inputs.json`. Check out the core at
`.local/azerothcore-wotlk`, playerbots in its `modules/mod-playerbots` directory, and vcpkg at
`.local/vcpkg`. The supported branch pairing is core `Playerbot` with module `master`.

Bootstrap vcpkg with `-disableMetrics`, then run from this project in PowerShell:

```powershell
& .\scripts\Install-Dependencies.ps1
& .\scripts\Configure-TestBuild.ps1
& .\scripts\Build-TestServer.ps1
```

The configure script discovers Visual Studio Build Tools 2026 and its bundled CMake. It accepts a
`-MySqlRoot` override for MySQL development headers and libraries. Nothing is installed into DrePack.
The build scripts do not provision databases or start services. A successful build still requires
an isolated runtime setup and visual checks in the WoW client to complete Milestone 0.
