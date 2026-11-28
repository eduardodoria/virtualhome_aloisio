// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef ray_h
#define ray_h

#include "Vector3.h"
#include "Plane.h"
#include "AABB.h"
#include "Sphere.h"
#include "OBB.h"
#include "Entity.h"
#include <cstdint>
#include <vector>

namespace doriax {

    class Scene;
    class Body2D;
    class Body3D;

    enum class RayFilter{
        BODY_2D,
        BODY_3D,
        BOUNDS // mesh world AABBs, needs no physics backend; ignores onlyStatic and the collision bits
    };

    struct RayReturn{
        bool hit;
        float distance;
        Vector3 point;
        Vector3 normal;
        Entity body;
        size_t shapeIndex;

        operator bool() const {
            return hit;
        }
    };

    /// A ray defined by an origin point and a direction/length vector. Used for raycasting — detecting
    /// which objects lie along the ray. Doriax supports raycasts against geometric volumes (AABB, OBB,
    /// Sphere, Plane), against the physics simulation (Body2D / Body3D), and against the bounds of
    /// every mesh in a scene, which needs no physics at all.
    /// https://docs.doriax.org/reference/classes/ray/
    class DORIAX_API Ray{

    private:

        Vector3 origin;
        Vector3 direction; // direction and length of the ray (anything beyond this length will not be a hit)

    public:

        static const RayReturn NO_HIT;

        Ray();
        Ray(const Ray &ray);
        Ray(Vector3 origin, Vector3 direction);

        Ray &operator=(const Ray &);
        Vector3 operator*(float t);

        /// `origin` is the start of the ray. `direction` is both the normalised direction and the maximum
        /// reach (its magnitude = ray length). Use `Camera::screenToRay()` to generate a ray from a screen
        /// pixel.
        void setOrigin(Vector3 point);
        /// `origin` is the start of the ray. `direction` is both the normalised direction and the maximum
        /// reach (its magnitude = ray length). Use `Camera::screenToRay()` to generate a ray from a screen
        /// pixel.
        Vector3 getOrigin() const;

        /// `origin` is the start of the ray. `direction` is both the normalised direction and the maximum
        /// reach (its magnitude = ray length). Use `Camera::screenToRay()` to generate a ray from a screen
        /// pixel.
        void setDirection(Vector3 direction);
        /// `origin` is the start of the ray. `direction` is both the normalised direction and the maximum
        /// reach (its magnitude = ray length). Use `Camera::screenToRay()` to generate a ray from a screen
        /// pixel.
        Vector3 getDirection() const;

        /// Returns `origin + direction * distance`. Hits report `distance` as a fraction of the ray, from 0
        /// at `origin` to 1 at `origin + direction`, so `getPoint(hit.distance)` is the hit point.
        Vector3 getPoint(float distance) const;

        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Plane& plane) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const AABB& box) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const OBB& obb) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Sphere& sphere) const;
#ifdef DORIAX_PHYSICS_2D
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Body2D& body) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Body2D& body, size_t shape) const;
#endif
#ifdef DORIAX_PHYSICS_3D
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Body3D& body) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(const Body3D& body, size_t shape) const;
#endif
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, bool onlyStatic) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, uint16_t categoryBits, uint16_t maskBits) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, bool onlyStatic, uint16_t categoryBits, uint16_t maskBits) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, Entity ignoreEntity) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, const std::vector<Entity>& ignoreEntities) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, bool onlyStatic, uint16_t categoryBits, uint16_t maskBits, Entity ignoreEntity) const;
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, bool onlyStatic, uint16_t categoryBits, uint16_t maskBits, const std::vector<Entity>& ignoreEntities) const;
#ifdef DORIAX_PHYSICS_3D
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D) const; // only 3D bodies
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, uint16_t categoryBits, uint16_t maskBits) const; // only 3D bodies
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, Entity ignoreEntity) const; // only 3D bodies
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, const std::vector<Entity>& ignoreEntities) const; // only 3D bodies
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, uint16_t categoryBits, uint16_t maskBits, Entity ignoreEntity) const; // only 3D bodies
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, uint16_t categoryBits, uint16_t maskBits, const std::vector<Entity>& ignoreEntities) const; // only 3D bodies
#endif

    private:

        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, RayFilter raytest, bool onlyStatic, uint16_t categoryBits, uint16_t maskBits, const std::vector<Entity>* ignoreEntities) const;
#ifdef DORIAX_PHYSICS_3D
        /// Multiple overloads for different collision targets:
        RayReturn intersects(Scene* scene, uint8_t broadPhaseLayer3D, uint16_t categoryBits, uint16_t maskBits, const std::vector<Entity>* ignoreEntities) const;
#endif
    };
    
}


#endif /* ray_h */
