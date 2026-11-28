// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef OCCLUDER2D_H
#define OCCLUDER2D_H

#include "Object.h"

namespace doriax{

    /// A shadow caster for 2D lights. An `Occluder2D` defines an outline (a quad derived from the
    /// entity's mesh, or a custom polygon) that blocks light from every shadow-enabled Light2D in the
    /// scene.
    /// https://docs.doriax.org/reference/classes/occluder2d/
    class DORIAX_API Occluder2D: public Object{
    public:
        Occluder2D(Scene* scene);
        Occluder2D(Scene* scene, Entity entity);
        virtual ~Occluder2D();

        /// Selects how the occluder outline is defined. See Occluder2DShape. Calling addVertex switches the
        /// shape to `POLYGON` automatically.
        void setShape(Occluder2DShape shape);
        /// Selects how the occluder outline is defined. See Occluder2DShape. Calling addVertex switches the
        /// shape to `POLYGON` automatically.
        Occluder2DShape getShape() const;

        /// Build a custom polygon outline in local space. Points are connected in order; with closed
        /// enabled the last point connects back to the first.
        void addVertex(Vector2 vertex);
        /// Build a custom polygon outline in local space. Points are connected in order; with closed
        /// enabled the last point connects back to the first.
        void addVertex(float x, float y);
        void clearVertices();
        unsigned int getVertexCount() const;

        /// Whether the polygon outline is a closed loop (last point connects to the first) or an open
        /// chain. Only relevant for the `POLYGON` shape — `AUTO_QUAD` is always closed.
        void setClosed(bool closed);
        /// Whether the polygon outline is a closed loop (last point connects to the first) or an open
        /// chain. Only relevant for the `POLYGON` shape — `AUTO_QUAD` is always closed.
        bool isClosed() const;

        /// Toggles the occluder without removing the component. Disabled occluders cast no shadows.
        void setEnabled(bool enabled);
        /// Toggles the occluder without removing the component. Disabled occluders cast no shadows.
        bool isEnabled() const;
    };

}

#endif //OCCLUDER2D_H
