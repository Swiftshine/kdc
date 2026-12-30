#include "scn/step/chara/WorldCage.hpp"

using namespace scn::step::chara;

WorldCage::WorldCage(scn::step::Component &rComp, gobj::Location &rArg2, float arg3, float arg4)
    : mComp(&rComp)
    , m_4(&rArg2)
    , mIsValid(false)
    , m_9(false)
    , mIsCorrected(false)
    , mIsCorrectedByMovedRect(false)
    , m_C(arg3)
    , m_10(arg4)
    , mCorrectedDiff(hel::math::Vector2(0.0f, 0.0f))
    , m_1C(getLimitRect())
{}

void WorldCage::proc() {

}

#pragma dont_inline on
void WorldCage::setIsValid(bool valid) {
    if (mIsValid == valid) return;

    mIsValid = valid;
    if (valid)
        m_1C = getLimitRect();
}
#pragma dont_inline off

bool WorldCage::isCorrectedByMovedRect() const {
    return mIsCorrectedByMovedRect;
}

hel::math::Vector2 WorldCage::getCorrectedDiff() const {
    return mCorrectedDiff; // todo : make this inline... somehow...
}

void WorldCage::changePadding(float arg1, float arg2) {
    m_C = arg1;
    m_10 = arg2;
}
