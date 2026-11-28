// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef BUNDLEMANAGER_H
#define BUNDLEMANAGER_H

#include "Export.h"
#include "Entity.h"
#include "EntityHandle.h"
#include <string>
#include <functional>
#include <vector>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace doriax {

    class Scene;

    // BundleManager registers named entity bundles and instantiates/destroys them at runtime.
    // A factory receives (Scene*, Entity root) and must return true on success. Failed
    // factories are not recorded; entities created during the call are rolled back.
    //
    // Each call creates its own root, so a bundle can be spawned any number of times. Entity IDs
    // are scene-local, so parent by name in the destination scene:
    //   BundleManager::createBundle("enemies/EnemyShip", mainScene, "spawn");
    //
    // Usage from C++ (standalone generated code):
    //   BundleManager::registerBundle(1, "enemies/EnemyShip", create_bundle_enemies_EnemyShip);
    //   Entity root = BundleManager::createBundle("enemies/EnemyShip", scene);
    //   BundleManager::destroyBundle(scene, root);
    //
    // Usage from Lua:
    //   local root = BundleManager.createBundle("enemies/EnemyShip", scene)
    //   BundleManager.destroyBundle(scene, root)
    //
    // An instance's scripts start in createBundle and stop in destroyBundle, which also removes
    // what was parented under the instance.
    //
    // An instance placed in a scene with BundleComponent::onDemand is only its root there:
    //   BundleManager::loadBundle(scene, root);    // creates its members
    //   BundleManager::unloadBundle(scene, root);  // removes them, the root stays

    /// A registry for reusable bundles — prefab-like groups of entities that can be spawned into any
    /// Scene at runtime. A bundle is authored in the editor and saved as a `.bundle` file (see
    /// Bundles).
    /// https://docs.doriax.org/reference/classes/bundlemanager/
    class DORIAX_API BundleManager {
    private:
        struct BundleEntry {
            uint32_t id;
            std::string name;
            std::function<bool(Scene*, Entity)> factory;
            std::function<bool(Scene*, Entity, bool)> destroyer;
        };

        struct BundleInstance {
            Entity rootEntity;
            Scene* scene;
            uint32_t bundleId;
            std::vector<Entity> entities; // all entities including root
            bool ownsRoot = true; // false when loaded on a root the scene made
        };

        static std::vector<BundleEntry> entries;

        static std::function<void(Scene*)> scriptStarter;
        static std::function<void(Scene*, Entity)> scriptStopper;
        static std::vector<std::pair<Scene*, Entity>> stoppingEntities;

        static std::vector<BundleInstance>& getInstances();
        static BundleEntry* findEntry(uint32_t id);
        static BundleEntry* findEntry(const std::string& name);
        static std::vector<BundleInstance>::iterator findInstance(Scene* scene, Entity rootEntity);
        static Entity instantiate(uint32_t id, Scene* scene, Entity parent);
        static Entity build(BundleEntry& entry, Scene* scene, Entity root, Entity parent);
        static bool release(Scene* scene, Entity rootEntity, bool keepRoot);

    public:
        // The factory must return true on success. Void-returning callables are accepted
        // and treated as always-successful. The destroyer's last argument asks it to keep the root.
        static void registerBundle(uint32_t id, const std::string& name, std::function<bool(Scene*, Entity)> factory, std::function<bool(Scene*, Entity, bool)> destroyer = nullptr);

        template<typename Factory>
        static auto registerBundle(uint32_t id, const std::string& name, Factory&& factory, std::function<bool(Scene*, Entity, bool)> destroyer = nullptr)
            -> std::enable_if_t<std::is_invocable_v<Factory&, Scene*, Entity>, void>
        {
            using Result = std::invoke_result_t<Factory&, Scene*, Entity>;
            if constexpr (std::is_void_v<Result>) {
                registerBundle(id, name, std::function<bool(Scene*, Entity)>(
                    [factory = std::forward<Factory>(factory)](Scene* scene, Entity root) mutable -> bool {
                        factory(scene, root);
                        return true;
                    }), std::move(destroyer));
            } else {
                registerBundle(id, name, std::function<bool(Scene*, Entity)>(
                    [factory = std::forward<Factory>(factory)](Scene* scene, Entity root) mutable -> bool {
                        return static_cast<bool>(factory(scene, root));
                    }), std::move(destroyer));
            }
        }

        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(const std::string& name, Scene* scene);
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(uint32_t id, Scene* scene);

        // Every overload creates the instance root; the third argument is the entity it is
        // parented to, looked up by name in `scene` for the string form.
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(const std::string& name, Scene* scene, const std::string& parentName);
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(uint32_t id, Scene* scene, const std::string& parentName);

        // For objects that already carry their own scene (Object, Button, ...)
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(const std::string& name, const EntityHandle& parent);
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(uint32_t id, const EntityHandle& parent);

        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(const std::string& name, Scene* scene, Entity parent);
        /// Spawns an instance of a registered bundle into a scene and returns the root entity of the new
        /// hierarchy, or a null entity if the name/ID is not found or the factory fails.
        static Entity createBundle(uint32_t id, Scene* scene, Entity parent);

        /// Destroys a bundle instance by its root entity. Its scripts stop first, then every entity the
        /// spawn created is removed together with anything parented under the instance since (children
        /// first, then the root). A bundle spawned under the instance goes through its own `destroyBundle`
        /// before that. The entity the instance was parented to is not touched. If the bundle was
        /// registered with a custom destroyer, that is called instead of the default destruction. Returns
        /// `false` if `rootEntity` is not a tracked bundle root. Note the argument order: scene first, then
        /// the root entity.
        static bool destroyBundle(Scene* scene, Entity rootEntity);

        // The members of an on-demand instance, under the root its scene made
        /// For an instance placed in a scene with On Demand ticked (see Instances loaded on demand), whose
        /// scene starts with only its root. `loadBundle` creates the bundle's members under that root and
        /// starts their scripts, as `createBundle` does for a spawned instance; it returns `true` when the
        /// instance is loaded, also when it already was, and `false` for an entity that is not an on-demand
        /// instance or whose bundle is not registered. `unloadBundle` stops the members' scripts and
        /// removes them with anything parented under them since; the root, its components, its own scripts
        /// and the children its scene gave it stay, so the instance can be loaded again. `isBundleLoaded`
        /// answers whether the members are there: always for an instance placed without On Demand or
        /// spawned with `createBundle`.
        static bool loadBundle(Scene* scene, Entity rootEntity);
        /// For an instance placed in a scene with On Demand ticked (see Instances loaded on demand), whose
        /// scene starts with only its root. `loadBundle` creates the bundle's members under that root and
        /// starts their scripts, as `createBundle` does for a spawned instance; it returns `true` when the
        /// instance is loaded, also when it already was, and `false` for an entity that is not an on-demand
        /// instance or whose bundle is not registered. `unloadBundle` stops the members' scripts and
        /// removes them with anything parented under them since; the root, its components, its own scripts
        /// and the children its scene gave it stay, so the instance can be loaded again. `isBundleLoaded`
        /// answers whether the members are there: always for an instance placed without On Demand or
        /// spawned with `createBundle`.
        static bool unloadBundle(Scene* scene, Entity rootEntity);
        /// For an instance placed in a scene with On Demand ticked (see Instances loaded on demand), whose
        /// scene starts with only its root. `loadBundle` creates the bundle's members under that root and
        /// starts their scripts, as `createBundle` does for a spawned instance; it returns `true` when the
        /// instance is loaded, also when it already was, and `false` for an entity that is not an on-demand
        /// instance or whose bundle is not registered. `unloadBundle` stops the members' scripts and
        /// removes them with anything parented under them since; the root, its components, its own scripts
        /// and the children its scene gave it stay, so the instance can be loaded again. `isBundleLoaded`
        /// answers whether the members are there: always for an instance placed without On Demand or
        /// spawned with `createBundle`.
        static bool isBundleLoaded(Scene* scene, Entity rootEntity);

        /// Look up a bundle's numeric ID by name, or its name by ID. Returns `0` / `""` if not found.
        static uint32_t getBundleId(const std::string& name);
        /// Look up a bundle's numeric ID by name, or its name by ID. Returns `0` / `""` if not found.
        static std::string getBundleName(uint32_t id);
        /// Returns all registered bundle names, in registration order. Use the `bundleCount` property (Lua)
        /// or `getBundleCount()` (C++) for the count.
        static std::vector<std::string> getBundleNames();
        static int getBundleCount();

        /// Destroys every tracked bundle instance belonging to `scene`, calling the appropriate destroyer
        /// for each. An instance spawned under another goes with it. C++-only; useful when tearing a scene
        /// down manually.
        static void destroyAllInstances(Scene* scene);
        // of a deleted scene, nothing is destroyed
        static void forgetInstances(Scene* scene);
        /// Removes all registered bundles and all tracked instances. Used by the editor when resetting
        /// state.
        static void clearAll();

        // start runs the scene's scripts not started yet, stop one entity's. Lua by default
        static void setScriptCallbacks(std::function<void(Scene*)> start, std::function<void(Scene*, Entity)> stop);

        // while destroyBundle stops its scripts
        /// Returns `true` while `destroyBundle` stops the scripts of that entity. A `start` callback skips
        /// such entities, so a script that spawns a bundle from its destructor does not restart what is
        /// being destroyed. C++-only.
        static bool isStopping(Scene* scene, Entity entity);
    };

} // namespace doriax

#endif // BUNDLEMANAGER_H
