#ifndef DONUT_SCN_STEP_CORE_MOVELIMIT_HPP
#define DONUT_SCN_STEP_CORE_MOVELIMIT_HPP

#include <hel/geo/Rect.hpp>

// clang-format off
namespace scn { namespace step { namespace core {

class MoveLimit {
public:
    // Merged into scn::step::camera::IndiviCamera::getViewRect() const
    hel::geo::Rect getLimitRect() const;
};

}}}
// clang-format on

#endif
