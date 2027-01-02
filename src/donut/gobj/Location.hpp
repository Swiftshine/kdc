#ifndef DONUT_GOBJ_LOCATION_HPP
#define DONUT_GOBJ_LOCATION_HPP

#include <hel/math/Vector3.hpp>

// clang-format off
namespace gobj {

class Location {
public:
    // Merged into hel::math::Vector3::Vector3(const hel::math::Vector3&)
    hel::math::Vector3 pos() const;
    hel::math::Vector3 prevPos() const;
    void setPos(hel::math::Vector3 &pos);
};

}
// clang-format on

#endif
