# Ambient Bot Stories — Milestone 0

Native, manual-only compatibility harness for the AzerothCore Playerbot fork with mod-playerbots.
This version is restricted to the designated GM observer character `Jerb`. It does not change bot AI,
movement, targeting, group membership, or bot chatter configuration. No database changes are supplied.

## Commands

Run these in-game as Jerb on a test server built with this module:

| Command | Behavior |
| --- | --- |
| `.story test ActorA ActorB` | Three-line conversation using ordinary player SAY |
| `.story monster ActorA ActorB` | Same exchange using MONSTER_SAY for presentation comparison |
| `.story status` | Dispatch progress and last result for this login |
| `.story cancel` | Cancel pending lines |

Replace ActorA and ActorB with the names of two online, same-faction real playerbots. Human players
and duplicate actors are rejected. Both actors must be within 30 yards of the observer and six yards
of each other, in compatible phases, visible, and in line of sight. Start outside combat.

The first line is scheduled after 1.5 seconds. Later lines are scheduled three seconds after each
preceding dispatch, so a slow server tick cannot emit all remaining lines in a burst. The nod uses
the core's `EMOTE_ONESHOT_YES` animation. Movement remains unrestricted, including during a scene.

Actors are resolved from GUIDs on the observer's current map during every active playback update.
Combat, death, teleportation, loss of eligibility, or excessive separation cancels remaining lines.
Logging out deletes observer-owned playback state. Only one test may run at a time for Jerb.
There is no automatic triggering, discovery scan, persistence, or cooldown in this manual harness.

Ordinary SAY and MONSTER_SAY are intentionally tested separately: the core implements player SAY
and monster speech through different dispatch paths. Both use universal language for this initial
same-faction presentation test. Successful server dispatch does not prove client bubble rendering.

## Build

Keep the authored module in this project's `modules/mod-ambient-bot-stories/` directory. The root
`scripts/Configure-TestBuild.ps1` copies it into the downloaded core, then configures an isolated build.
`scripts/Build-TestServer.ps1` builds the worldserver. No build outputs are installed into DrePack.

The initial test build uses `SCRIPTS=minimal-static` to reduce compilation work. Full scripted world
content and the repack's other modules are not part of this compatibility build. Reconfigure with
full scripts before treating it as a general play server.

Test-server database provisioning and in-client validation must be completed before Milestone 0 can
be marked complete. Do not point the new server at the live DrePack databases.
