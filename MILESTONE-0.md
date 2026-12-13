# Milestone 0 — Compatibility Test

Status: Initial setup inspected on 2026-11-05. Compatibility exchange not yet run. See [SERVER-SETUP.md](SERVER-SETUP.md) for findings and implementation constraints.

## Setup information to establish

- Server host: this PC, another Windows machine, or another environment.
- Core source checkout and deployed server paths, or repack name/version if source is unavailable.
- Core and mod-playerbots branches/commits, preferably read from their checkouts.
- Available build workflow and whether a server rebuild/restart is practical.
- Whether Eluna is installed and its version if available.
- Client build, relevant chat/bubble addons, and existing bot chatter configuration.
- Observer setup: ordinary logged-in character, GM flight, or remote viewpoint.
- Access to a GM character and a suitable quiet test location with two real playerbots.

Do not collect database passwords, account passwords, or other credentials in project documentation.

## Intended manual exchange

1. Actor A: "Keep your eyes open; the road ahead isn't quiet." with a talk emote.
2. After approximately three seconds, Actor B: "It never is around these parts." with a nod emote.
3. After approximately three seconds, Actor A: "Check your straps. We move soon." with a point emote.

Use real playerbots, not substitute creature NPCs. Exact dispatch and scheduling APIs must be verified against the installed revisions before implementation.

## Acceptance checks

- Both actors are positively identified as bots; human players are excluded.
- Correct speaker names and overhead bubbles appear on the observer client.
- Lines are legible and arrive in order with appropriate spacing.
- Emotes display correctly; incompatible animation choices are documented.
- Language/faction handling is understood for the tested pair.
- Existing bot chatter behavior is recorded.
- Stationary and normally moving bots retain their existing behavior during dispatch.
- Missing actors or combat during the exchange stop remaining lines safely.
- Test trigger, reproduction steps, versions, and observed results are recorded.

## Results

Local setup inspection is complete. The repack contains a static worldserver executable and no source checkout was found inside its installation. No evidence of Eluna was found in the inspected configuration, startup log, or executable string checks. A native source build is the recommended implementation path, subject to dependency and version compatibility checks. Speech/emote dispatch and the actual client presentation remain unverified.
