// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SCRIPT_BASE_H
#define SCRIPT_BASE_H

#include "Scene.h"
#include "Entity.h"

namespace doriax {

    /// The base class for all C++ gameplay scripts attached to entities. To create a component script
    /// in C++, inherit from `ScriptBase` and register engine events with `REGISTER_ENGINE_EVENT` (there
    /// are no virtual `update` overrides).
    /// https://docs.doriax.org/reference/classes/scriptbase/
    class DORIAX_API ScriptBase {
    protected:
        Scene* scene;
        Entity entity;

    public:
        ScriptBase(Scene* scene, Entity entity);
        ~ScriptBase() = default;

        Scene* getScene() const;
        Entity getEntity() const;
    };

}

#endif //SCRIPT_BASE_H