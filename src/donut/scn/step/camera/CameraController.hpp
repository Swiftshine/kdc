#ifndef DONUT_SCN_STEP_CAMERA_CAMERACONTROLLER_HPP
#define DONUT_SCN_STEP_CAMERA_CAMERACONTROLLER_HPP

#include <hel/geo/Rect.hpp>

// clang-format off
namespace scn { namespace step { namespace camera {

class CameraController {
public:
    bool isLocked() const;
    hel::geo::Rect getLockRect() const;
    hel::geo::Rect getLockRectTarget() const;
};

}}}
// clang-format on

#endif
