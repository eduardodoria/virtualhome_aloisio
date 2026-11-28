// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef WEBPORTAL_H
#define WEBPORTAL_H

#include "Export.h"
#include "util/FunctionSubscribe.h"
#include <functional>
#include <mutex>
#include <string>
#include <vector>

namespace doriax {

    // The game portal a web export targets, chosen in the project settings
    enum class WebPortalType{
        NONE,
        CRAZYGAMES,
        POKI,
        GAMEDISTRIBUTION,
        YANDEX,
        YOUTUBE
    };

    // Sent to the platform as integers, so keep the order
    enum class WebPortalAdType{
        MIDGAME,
        REWARDED
    };

    enum class WebPortalEnvironment{
        UNINITIALIZED,
        DISABLED, // no portal SDK, it failed to load, or the portal refuses this domain
        LOCAL, // localhost, where most portals show test ads
        PORTAL
    };

    // What a platform with a portal SDK implements, see System::getWebPortalBackend.
    // Called from the engine thread, it answers through the WebPortal::system* callbacks.
    class DORIAX_API WebPortalBackend {
    public:
        virtual ~WebPortalBackend() = default;

        virtual WebPortalType getType() = 0;
        // Calls made before the SDK finishes initializing wait for it
        virtual void initialize() = 0;
        virtual void requestAd(WebPortalAdType type) = 0;
        virtual void gameplayStart() = 0;
        virtual void gameplayStop() = 0;
        virtual void loadingStart() = 0;
        virtual void loadingStop() = 0;
        virtual void happytime() = 0;
        virtual void loadData() = 0;
        virtual void saveData(const std::string& data) = 0;
    };

    // Game portal SDKs of web exports, like CrazyGames and Poki. Results arrive as events
    // at the start of a frame, and the engine pauses while an ad or a portal screen shows.
    /// The SDK of a web game portal, behind one API: ads, gameplay and loading events, and cloud saves.
    /// A web export builds in the portal chosen with Game Portal in the project's Web settings:
    /// CrazyGames, Poki, GameDistribution, Yandex Games or YouTube Playables. Without one, and on every
    /// other platform, the calls do nothing and ads and saves report errors.
    /// https://docs.doriax.org/reference/classes/webportal/
    class DORIAX_API WebPortal {

        friend class Engine;

    private:
        static WebPortalEnvironment environment;

        static std::mutex eventMutex;
        static std::vector<std::function<void()>> pendingEvents;

        static void postEvent(std::function<void()> event);

        // Called by Engine
        static void dispatchEvents();
        static void clearSubscriptions();
        static void removeSubscriptionsByTag(const std::string& substring);
        static void reset();

    public:
        /// The portal this build includes, or `NONE`. It reflects the build, not where the page runs: see
        /// `getEnvironment()` for that.
        static WebPortalType getPortal();

        // Loads the portal SDK; call it at startup, as some portals pause or mute the game.
        // onInitialized tells the environment it runs in.
        /// Loads the portal's SDK and starts it. Call it once at startup, as some portals pause or mute the
        /// game from the start. `onInitialized(environment)` reports where the game runs.
        static void initialize();
        /// Where the game runs, known once `onInitialized` fired. `isAvailable()` is true for `LOCAL` and
        /// `PORTAL`, when the SDK works.
        static WebPortalEnvironment getEnvironment();
        // Initialized on the portal or localhost
        static bool isAvailable();

        // A rewarded ad grants its reward with onAdFinished. Portals decide when a midgame
        // ad plays, so a request may show none.
        /// Asks the portal for an ad: `MIDGAME` at a natural break, or `REWARDED` when the player chose to
        /// watch one for a reward. `onAdStarted` and `onAdFinished` report an ad that played, and
        /// `onAdError(type, code, message)` one that did not. Grant a reward only in `onAdFinished`.
        static void requestAd(WebPortalAdType type);

        // Gameplay starts at play and resume, and stops at every break: menus, pauses, level ends
        /// Tell the portal when the player is playing: start at play and on resume, stop at every break,
        /// such as menus, pauses, and the end of a level. Portals use it to time their ads. CrazyGames,
        /// Poki and Yandex Games use it; the others ignore it.
        static void gameplayStart();
        static void gameplayStop();
        // Around loading screens; Yandex and YouTube require loadingStop once the game is playable
        /// Bracket loading screens. Call `loadingStop()` once the game can be played: Yandex Games and
        /// YouTube Playables require it. CrazyGames and Poki also use `loadingStart()`.
        static void loadingStart();
        static void loadingStop();
        // A happy moment, like a level completed
        /// Marks a happy moment, like a level completed or a record beaten. CrazyGames and Poki use it.
        static void happytime();

        // Cloud save of one string. YouTube allows no other save, and refuses it before a loadData.
        /// The cloud save of YouTube Playables, kept in the player's account as one string. `loadData()`
        /// reports `onDataLoaded(data)`, with an empty string when nothing was saved yet, or
        /// `onDataLoadFailed(message)`. `saveData()` reports only failures, through
        /// `onDataSaveFailed(message)`. YouTube refuses saves made before a `loadData()`.
        static void loadData();
        static void saveData(const std::string& data);

        static FunctionSubscribe<void(WebPortalEnvironment)> onInitialized;
        static FunctionSubscribe<void(WebPortalAdType)> onAdStarted;
        static FunctionSubscribe<void(WebPortalAdType)> onAdFinished;
        // code: unfilled when no ad played, unavailable without a portal, other for other failures
        // (like a rewarded ad closed early), or a CrazyGames code like adCooldown
        static FunctionSubscribe<void(WebPortalAdType, std::string, std::string)> onAdError;
        // data is empty when nothing was saved yet
        static FunctionSubscribe<void(std::string)> onDataLoaded;
        static FunctionSubscribe<void(std::string)> onDataLoadFailed;
        static FunctionSubscribe<void(std::string)> onDataSaveFailed;

        // Platform callbacks, safe from any thread
        static void systemInitialized(WebPortalEnvironment environment, const std::string& error);
        static void systemAdStarted(WebPortalAdType type);
        static void systemAdFinished(WebPortalAdType type);
        static void systemAdError(WebPortalAdType type, const std::string& code, const std::string& message);
        static void systemDataLoaded(const std::string& data);
        static void systemDataLoadFailed(const std::string& message);
        static void systemDataSaveFailed(const std::string& message);
    };

}

#endif //WEBPORTAL_H
