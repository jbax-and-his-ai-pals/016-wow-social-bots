# Ambient Bot Storytelling Roadmap

## Scope

Build ambient storytelling around existing AzerothCore 3.3.5a playerbot behavior. Bots deliver authored overhead dialogue and emotes while their existing AI retains control of movement, targeting, and combat.

Social simulation is deferred: companion selection, relationship-driven destinations, forced following, formation control, rivalry mechanics, and offscreen relationship growth are outside the initial scope.

Target environment: Windows 11, AzerothCore with mod-playerbots, approximately 1,500 active bots. Exact installed versions remain to be established.

Observer-driven discovery avoids scanning the entire bot population. Initial tuning values are a 30-yard observer radius, a 1,500 ms pulse, and a 6-yard actor separation limit. These are starting values, not fixed requirements. Less than 1% server update overhead is a measurement target, not a guarantee.

## Milestone 0 — Real-bot compatibility test

Status: Started; collecting server setup details before implementation.

Enabled behavior: Two real bots deliver a manually triggered conversation with overhead bubbles and emotes while continuing their normal behavior.

- Record exact core, playerbot, client, and optional Eluna versions.
- Establish the observer setup and a safe test location.
- Identify actual playerbots reliably and exclude human players.
- Prove speech bubbles, emotes, language handling, and readability on the target client.
- Check coexistence with existing bot chatter.
- Verify that dispatch does not alter movement, targeting, or combat behavior.
- Choose the implementation path based on capabilities verified in the installed revisions.

Exit: A reproducible exchange between two real playerbots works on the target client. Supported APIs and any limitations are documented.

## Milestone 1 — Automatic nearby scenes

Enabled behavior: Nearby stationary bots converse automatically when the observer approaches, with cooldowns and clean cancellation when interrupted.

- Scan around one designated observer character.
- Select two nearby, alive, stationary bots outside combat with compatible map, instance, phase, and suitable visibility.
- Reserve actors before randomized initial staging delay; reservation does not control bot AI.
- Play a small collection of short, authored exchanges.
- Apply actor, pair, and local-area cooldowns; allow one active scene near the observer.
- Resolve actor identifiers safely and revalidate conditions before each line.
- Cancel on combat, actor disappearance, excessive separation, or observer departure; release reservations on every exit path.

Exit: Scenes trigger naturally without overlap or immediate repetition and cancel cleanly. No database persistence required.

## Milestone 2 — Contextual variety

Enabled behavior: Bots select varied conversations appropriate to their location, activity, and participants.

- Load validated story definitions from the world database.
- Select by zone/area, actor count, faction/language compatibility, and activity.
- Define speaker roles and unambiguous line-delay semantics.
- Add weighted selection and recent-story history.
- Support town chatter, roadside pauses, and post-combat recovery.
- Add GM commands to trigger, inspect, cancel, and explain rejected scenes.
- Reference only established facts; shared-history claims require recorded history.

Exit: Several contexts produce appropriate, varied dialogue and selection failures are diagnosable.

## Milestone 3 — Traveling dialogue

Enabled behavior: Bots already traveling together exchange short conversations without changing routes or movement.

- Prefer existing party members or bots with sustained proximity and aligned movement across observations.
- Use short exchanges suited to travel.
- Cancel on divergence, teleportation, combat, or departure from observer range.
- Do not force following, stopping, facing, or formation changes.

Exit: Exchanges remain readable during normal travel without interfering with navigation or combat.

## Milestone 4 — Familiarity and persistence

Enabled behavior: Recurring pairs remember observed interactions across restarts and unlock more familiar dialogue.

- Track bounded pair history from observed participation and completed scenes.
- Unlock dialogue without changing bot decisions.
- Debounce progression and cap/prune relationships.
- Persist runtime history in the characters database using bounded asynchronous batches.
- Define retry, shutdown, pruning, and acceptable crash-loss behavior.
- Keep authored content in the world database.

Exit: Familiarity survives restarts, unlocks appropriate dialogue, and respects memory/database budgets.

## Milestone 5 — Group scenes and operational validation

Enabled behavior: Three or more bots participate in stationary conversations, coordinated across observers with validated crowded-area performance.

- Begin with an optional third actor in suitable stationary settings.
- Deduplicate scenes across observers and share actor reservations.
- Bound discovery, pair checks, active scenes, and queued work.
- Exercise crowded hubs, observer movement, disconnects, deaths, and repeated interruptions.
- Compare server update time with and without the module under equivalent load.

Exit: Stable operation at the intended bot population and local density, with measured performance results.
