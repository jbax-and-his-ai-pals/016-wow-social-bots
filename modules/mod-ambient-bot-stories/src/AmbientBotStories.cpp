/*
 * Ambient Bot Storytelling - Milestone 0 compatibility harness.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "Chat.h"
#include "ChatCommandTags.h"
#include "CommandScript.h"
#include "DataMap.h"
#include "EventMap.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotMgr.h"
#include "PlayerScript.h"
#include "SharedDefines.h"
#include "WorldSession.h"

#include <array>
#include <chrono>
#include <string>

using namespace Acore::ChatCommands;

namespace AmbientStories
{
    // Deliberately limited to the designated test observer for Milestone 0.
    constexpr char ObserverName[] = "Jerb";
    std::string const SceneKey = "AmbientStories.CompatibilityScene";
    constexpr float ObserverRadius = 30.0f;
    constexpr float PairRadius = 6.0f;
    constexpr std::chrono::milliseconds FirstLineDelay{1500};
    constexpr std::chrono::milliseconds LineSpacing{3000};
    constexpr uint32 LineEvent = 1;

    struct Line
    {
        uint8 Speaker;
        char const* Text;
        uint32 Emote;
    };

    constexpr std::array<Line, 3> Lines = {{
        { 0, "Keep your eyes open; the road ahead isn't quiet.", EMOTE_ONESHOT_TALK },
        { 1, "It never is around these parts.", EMOTE_ONESHOT_YES },
        { 0, "Check your straps. We move soon.", EMOTE_ONESHOT_POINT }
    }};

    struct Scene : DataMap::Base
    {
        std::array<ObjectGuid, 2> Actors;
        EventMap Events;
        uint32 MapId = 0;
        uint32 InstanceId = 0;
        uint8 NextLine = 0;
        bool Active = false;
        bool MonsterSay = false;
        std::string Result = "No test has run this login.";
    };

    bool IsBot(Player* player)
    {
        return player && PlayerbotsMgr::instance().GetPlayerbotAI(player);
    }

    bool IsObserver(Player* player)
    {
        return player && player->GetName() == ObserverName && !IsBot(player);
    }

    void Finish(Player* observer, Scene& scene, std::string const& result)
    {
        scene.Active = false;
        scene.Events.Reset();
        scene.Result = result;
        ChatHandler(observer->GetSession()).PSendSysMessage("Story test: {}", result);
        LOG_INFO("module.ambientstories", "Observer {}: {}", observer->GetName(), result);
    }

    std::string Validate(Player* observer, Scene const& scene, std::array<Player*, 2>& actors)
    {
        if (!observer->IsInWorld() || !observer->IsAlive() || observer->IsInCombat()
            || observer->IsBeingTeleported())
            return "Observer unavailable, dead, in combat, or teleporting.";

        if (observer->GetMapId() != scene.MapId || observer->GetInstanceId() != scene.InstanceId)
            return "Observer changed map or instance.";

        for (std::size_t index = 0; index < actors.size(); ++index)
        {
            actors[index] = ObjectAccessor::GetPlayer(*observer, scene.Actors[index]);
            Player* actor = actors[index];
            if (!IsBot(actor))
                return "An actor is no longer an online bot on this map.";

            if (!actor->IsAlive() || actor->IsInCombat() || actor->IsBeingTeleported())
                return "An actor died, entered combat, or started teleporting.";

            if (!observer->InSamePhase(actor) || !observer->IsWithinDistInMap(actor, ObserverRadius)
                || !observer->IsWithinLOSInMap(actor) || !observer->CanSeeOrDetect(actor))
                return "An actor is outside observer range, phase, line of sight, or visibility.";

            if (actor->GetTeamId() != observer->GetTeamId())
                return "Milestone 0 requires actors of the observer's faction.";
        }

        if (!actors[0]->IsWithinDistInMap(actors[1], PairRadius)
            || !actors[0]->InSamePhase(actors[1]) || !actors[0]->IsWithinLOSInMap(actors[1]))
            return "Actors are more than six yards apart or cannot see each other.";

        return {};
    }

    class Commands : public CommandScript
    {
    public:
        Commands() : CommandScript("ambient_story_commands") { }

        ChatCommandTable GetCommands() const override
        {
            static ChatCommandTable storyCommands =
            {
                { "test", StartSay, SEC_GAMEMASTER, Console::No },
                { "monster", StartMonster, SEC_GAMEMASTER, Console::No },
                { "status", Status, SEC_GAMEMASTER, Console::No },
                { "cancel", Cancel, SEC_GAMEMASTER, Console::No }
            };
            static ChatCommandTable commands = { { "story", storyCommands } };
            return commands;
        }

        static bool CheckObserver(ChatHandler* handler)
        {
            if (IsObserver(handler->GetPlayer()))
                return true;

            handler->SendErrorMessage("This compatibility build is restricted to GM character Jerb.");
            return false;
        }

        static bool Start(ChatHandler* handler, PlayerIdentifier actorA, PlayerIdentifier actorB, bool monsterSay)
        {
            if (!CheckObserver(handler))
                return false;

            Player* observer = handler->GetPlayer();
            Scene* scene = observer->CustomData.GetDefault<Scene>(SceneKey);
            if (scene->Active)
            {
                handler->SendErrorMessage("A scene is already running; use .story cancel first.");
                return false;
            }

            if (actorA.GetGUID() == actorB.GetGUID())
            {
                handler->SendErrorMessage("Choose two different real playerbots.");
                return false;
            }

            scene->Actors = { actorA.GetGUID(), actorB.GetGUID() };
            scene->MapId = observer->GetMapId();
            scene->InstanceId = observer->GetInstanceId();
            std::array<Player*, 2> actors = {};
            std::string reason = Validate(observer, *scene, actors);
            if (!reason.empty())
            {
                scene->Result = "Rejected: " + reason;
                handler->SendErrorMessage("{}", scene->Result);
                return false;
            }

            scene->NextLine = 0;
            scene->MonsterSay = monsterSay;
            scene->Active = true;
            scene->Result = "Running";
            scene->Events.Reset();
            scene->Events.ScheduleEvent(LineEvent, FirstLineDelay);
            handler->PSendSysMessage("Story test: {} and {}, mode {}. First line in 1.5 seconds.",
                actors[0]->GetName(), actors[1]->GetName(), monsterSay ? "MONSTER_SAY" : "SAY");
            LOG_INFO("module.ambientstories", "Started {} test for {} with {} and {}",
                monsterSay ? "MONSTER_SAY" : "SAY", observer->GetName(),
                scene->Actors[0].ToString(), scene->Actors[1].ToString());
            return true;
        }

        static bool StartSay(ChatHandler* handler, PlayerIdentifier actorA, PlayerIdentifier actorB)
        {
            return Start(handler, actorA, actorB, false);
        }

        static bool StartMonster(ChatHandler* handler, PlayerIdentifier actorA, PlayerIdentifier actorB)
        {
            return Start(handler, actorA, actorB, true);
        }

        static bool Status(ChatHandler* handler)
        {
            if (!CheckObserver(handler))
                return false;

            Scene* scene = handler->GetPlayer()->CustomData.Get<Scene>(SceneKey);
            if (!scene)
                handler->SendSysMessage("Story test: no test has run this login.");
            else
                handler->PSendSysMessage("Story test: {}. Lines dispatched: {}/{}. Mode: {}.",
                    scene->Result, scene->NextLine, Lines.size(), scene->MonsterSay ? "MONSTER_SAY" : "SAY");
            return true;
        }

        static bool Cancel(ChatHandler* handler)
        {
            if (!CheckObserver(handler))
                return false;

            Scene* scene = handler->GetPlayer()->CustomData.Get<Scene>(SceneKey);
            if (scene && scene->Active)
                Finish(handler->GetPlayer(), *scene, "Canceled by GM.");
            else
                handler->SendSysMessage("Story test: no scene is running.");
            return true;
        }
    };

    class Playback : public PlayerScript
    {
    public:
        Playback() : PlayerScript("ambient_story_playback",
            { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }

        void OnPlayerUpdate(Player* observer, uint32 diff) override
        {
            if (observer->GetName() != ObserverName)
                return;

            Scene* scene = observer->CustomData.Get<Scene>(SceneKey);
            if (!scene || !scene->Active)
                return;

            std::array<Player*, 2> actors = {};
            std::string reason = Validate(observer, *scene, actors);
            if (!reason.empty())
            {
                Finish(observer, *scene, "Canceled: " + reason);
                return;
            }

            scene->Events.Update(diff);
            if (scene->Events.ExecuteEvent() != LineEvent)
                return;

            Line const& line = Lines[scene->NextLine];
            Player* speaker = actors[line.Speaker];
            if (scene->MonsterSay)
                speaker->Talk(line.Text, CHAT_MSG_MONSTER_SAY, LANG_UNIVERSAL, ObserverRadius, nullptr);
            else
                speaker->Say(line.Text, LANG_UNIVERSAL);
            speaker->HandleEmoteCommand(line.Emote);
            ++scene->NextLine;

            LOG_INFO("module.ambientstories", "Dispatched line {} of {} via {} from {}",
                scene->NextLine, Lines.size(), scene->MonsterSay ? "MONSTER_SAY" : "SAY", speaker->GetName());
            if (scene->NextLine == Lines.size())
                Finish(observer, *scene, "Completed dispatch; confirm bubbles and animations on the client.");
            else
                scene->Events.ScheduleEvent(LineEvent, LineSpacing);
        }

        void OnPlayerLogout(Player* observer) override
        {
            // Scene state belongs to the observer and contains no retained actor pointers.
            observer->CustomData.Erase(SceneKey);
        }

        bool OnPlayerBeforeTeleport(Player* observer, uint32 /*map*/, float /*x*/, float /*y*/, float /*z*/,
            float /*orientation*/, uint32 /*options*/, Unit* /*target*/) override
        {
            Scene* scene = observer->CustomData.Get<Scene>(SceneKey);
            if (scene && scene->Active)
                Finish(observer, *scene, "Canceled: observer teleport requested.");
            return true;
        }
    };
}

void Addmod_ambient_bot_storiesScripts()
{
    new AmbientStories::Commands();
    new AmbientStories::Playback();
}
