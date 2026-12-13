# Milestone 0 Test Runbook

Use the isolated development realm for these checks. It uses a separate MySQL data directory and
four `ambient_*` databases. The existing DrePack account/character records are not imported.

## Build and stage

After the source and dependency setup in [README.md](README.md):

```powershell
& .\scripts\Configure-TestBuild.ps1
& .\scripts\Build-TestServer.ps1
& .\scripts\Build-TestServer.ps1 -Target authserver
python scripts/Prepare-TestRuntime.py
& .\scripts\Stage-TestBinaries.ps1
```

The runtime configuration directory is `.local/runtime/configs/`. Windows core module configs are
resolved relative to the working directory, so run the staged executables from `.local/runtime/`.
OpenSSL's matching DLLs and legacy provider must be beside the executables. Boost uses static
libraries with the dynamic MSVC runtime; OpenSSL uses its DLL build.

## Isolated database

The MySQL data directory is `.local/runtime/mysql-data/`. It has been initialized for this workspace.
Do not initialize it a second time. The instance uses `.local/runtime/mysql.ini`, binds to loopback,
and listens on port 3307. Generated database credentials are stored only in ignored runtime files.

For a newly initialized test instance, `python scripts/Bootstrap-TestDatabase.py` verifies its data
directory before creating the four test schemas and restricted database user. Subsequent runs reuse
its private root client options. Schema tables are loaded by the source server's database updater.

Auth listens on port 3725 and world on 8086. After the auth schema is loaded, its realm record needs
port 8086 and the name `Ambient Story Test`. A test GM account and character named `Jerb` must exist
on this isolated realm; the character's faction should match the two actors.

## Client checks

The test client must connect to auth endpoint `127.0.0.1:3725`. Preserve its original realm setting
before any change and restore it when returning to DrePack. Enable speech bubbles for the test.

1. Bring two same-faction real playerbots within six yards of each other and 30 yards of Jerb in a
   quiet area. Note their exact names and their existing stationary or moving activity.
2. Run `.story test ActorA ActorB`. Observe the three lines, speaker names, and talk/nod/point emotes.
3. Repeat with `.story monster ActorA ActorB` and compare overhead bubbles with ordinary SAY.
4. Run `.story status` after each exchange. Completion means server dispatch finished; confirm the
   actual client presentation separately.
5. Trigger another exchange and run `.story cancel` before the second line. Confirm no further lines.
6. Try the same actor twice and try a human actor; confirm rejection.
7. Test interruptions: actor combat/death/separation or departure; observer teleport or logout.
8. Repeat an exchange while the bots are naturally moving together. Confirm their navigation and
   combat responses remain intact.

The manual test has no cooldown, automatic discovery, or persistent familiarity. The first line is
delayed 1.5 seconds, with at least three seconds between later lines. One scene may run at a time.

Record actual results in [MILESTONE-0.md](MILESTONE-0.md). Do not mark visual or behavior checks as
passed based only on a clean build or log messages.
