#ifndef DONUT_SCN_STEP_CHARA_WORLDCAGE_HPP
#define DONUT_SCN_STEP_CHARA_WORLDCAGE_HPP

#include <hel/math/Vector2.hpp>
#include <hel/geo/Rect.hpp>

#include "scn/step/Component.hpp"
#include "gobj/Location.hpp"

// clang-format off
namespace scn { namespace step { namespace chara {

class WorldCage {
public:
    WorldCage(scn::step::Component &rComp, gobj::Location &rArg2, float arg3, float arg4);

    void proc();
    void setIsValid(bool valid);
    bool isCorrectedByMovedRect() const;
    hel::geo::Rect getLimitRect() const;
    hel::math::Vector2 getCorrectedDiff() const;
    void changePadding(float paddingX, float paddingY);
    // Merged into nururi::Nururi::isValid() const
    bool isValid() const;
    // Merged into app::Reset::canFrameUpdate() const
    bool isCorrected() const;
private:
    /* 0x00 */ scn::step::Component *mComp;
    /* 0x04 */ gobj::Location *mLocation;
    /* 0x08 */ bool mIsValid;
    /* 0x09 */ bool m_9;
    /* 0x0A */ bool mIsCorrected;
    /* 0x0B */ bool mIsCorrectedByMovedRect;
    /* 0x0C */ float mPaddingX;
    /* 0x10 */ float mPaddingY;
    /* 0x14 */ hel::math::Vector2 mCorrectedDiff;
    /* 0x1C */ hel::geo::Rect mLimitRect;
};

}}}
// clang-format on

#endif
