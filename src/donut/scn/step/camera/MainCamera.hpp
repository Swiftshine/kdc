#ifndef DONUT_SCN_STEP_CAMERA_MAINCAMERA_HPP
#define DONUT_SCN_STEP_CAMERA_MAINCAMERA_HPP

#include <hel/geo/Rect.hpp>

// clang-format off
namespace scn { namespace step { namespace camera {

class MainCamera {
public:
    hel::geo::Rect getWorldRect() const;
};

}}}
// clang-format on

#endif
