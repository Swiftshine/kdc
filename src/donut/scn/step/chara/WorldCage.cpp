#include "scn/step/chara/WorldCage.hpp"

#include <hel/math/Math.hpp>

using namespace scn::step::chara;

WorldCage::WorldCage(scn::step::Component &rComp, gobj::Location &rArg2, float paddingX, float paddingY)
    : mComp(&rComp)
    , m_4(&rArg2)
    , mIsValid(false)
    , m_9(false)
    , mIsCorrected(false)
    , mIsCorrectedByMovedRect(false)
    , mPaddingX(paddingX)
    , mPaddingY(paddingY)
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

void WorldCage::changePadding(float paddingX, float paddingY) {
    mPaddingX = paddingX;
    mPaddingY = paddingY;
}

#pragma dont_inline on
hel::geo::Rect WorldCage::getLimitRect() const {
    hel::geo::Rect cameraRect = mComp->mainCamera()->getWorldRect();

    if (mComp->cameraController()->isLocked()) {
        cameraRect = mComp->cameraController()->getLockRect();
        cameraRect.margeUnion(mComp->cameraController()->getLockRectTarget());
    }

    hel::geo::Rect limitRect = mComp->moveLimit()->getLimitRect();
    limitRect.mMinX = hel::math::Math::Max<float>(cameraRect.mMinX, limitRect.mMinX);
    limitRect.mMaxX = hel::math::Math::Min<float>(cameraRect.mMaxX, limitRect.mMaxX);
    limitRect.mMinY = hel::math::Math::Min<float>(cameraRect.mMinY, limitRect.mMinY);
    limitRect.mMaxY = hel::math::Math::Max<float>(cameraRect.mMaxY, limitRect.mMaxY);

    float paddedXMax;
    float paddedXMin;

    paddedXMin = limitRect.mMinX + mPaddingX;
    limitRect.mMinX = paddedXMin;
    paddedXMax = limitRect.mMaxX - mPaddingX;
    limitRect.mMaxX = paddedXMax;

    limitRect.mMinY -= mPaddingY;
    if (paddedXMin > paddedXMax) {
        float unk = (paddedXMin + paddedXMax) * 0.5f;
        limitRect.mMinX = unk;
        limitRect.mMaxX = unk;
    }

    if (limitRect.mMaxY > limitRect.mMinY) {
        float unk = (limitRect.mMaxY + limitRect.mMinY) * 0.5f;
        limitRect.mMaxY = unk;
        limitRect.mMinY = unk;
    }

    return limitRect;
}
