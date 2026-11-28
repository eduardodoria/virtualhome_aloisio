// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef CONTAINER_H
#define CONTAINER_H

#include "UILayout.h"

namespace doriax{
    /// An invisible layout container that automatically arranges child UI elements in a vertical or
    /// horizontal stack, with optional wrapping. Add UI children as child entities of the container's
    /// Object; the container measures and positions them each frame.
    /// https://docs.doriax.org/reference/classes/container/
    class DORIAX_API Container: public UILayout{

    public:
        Container(Scene* scene);
        Container(Scene* scene, Entity entity);
        virtual ~Container();
        
        /// Layout direction.
        void setType(ContainerType type);
        /// Layout direction.
        ContainerType getType() const;
        /// When `true` and the layout is a wrap type, the cells are distributed evenly to fill the
        /// available space.
        void setUseAllWrapSpace(bool useAllWrapSpace);
        /// When `true` and the layout is a wrap type, the cells are distributed evenly to fill the
        /// available space.
        bool isUseAllWrapSpace() const;

        /// Fixed cell size used when the layout type is `VERTICAL_WRAP` or `HORIZONTAL_WRAP`.
        void setWrapCellWidth(unsigned int width);
        /// Fixed cell size used when the layout type is `VERTICAL_WRAP` or `HORIZONTAL_WRAP`.
        unsigned int getWrapCellWidth() const;
        /// Fixed cell size used when the layout type is `VERTICAL_WRAP` or `HORIZONTAL_WRAP`.
        void setWrapCellHeight(unsigned int height);
        /// Fixed cell size used when the layout type is `VERTICAL_WRAP` or `HORIZONTAL_WRAP`.
        unsigned int getWrapCellHeight() const;

        /// Returns the total size of all laid-out children. Use this to size a Scrollbar relative to the
        /// visible area.
        unsigned int getContentWidth() const;
        /// Returns the total size of all laid-out children. Use this to size a Scrollbar relative to the
        /// visible area.
        unsigned int getContentHeight() const;

        /// Forces an immediate layout recalculation. Normally the container updates automatically each
        /// frame, but you can call this after batch-adding children to avoid a one-frame lag.
        void resize();

        /// Controls whether a specific child slot expands to fill available space. When `expand` is `true`,
        /// the slot grows to fill the remaining parent area not occupied by fixed-size children.
        void setBoxExpand(bool expand);
        /// Controls whether a specific child slot expands to fill available space. When `expand` is `true`,
        /// the slot grows to fill the remaining parent area not occupied by fixed-size children.
        void setBoxExpand(size_t id, bool expand);
        bool isBoxExpand(size_t id) const;
    };
}

#endif //CONTAINER_H