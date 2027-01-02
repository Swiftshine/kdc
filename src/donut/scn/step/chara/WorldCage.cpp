#include "scn/step/chara/WorldCage.hpp"

#include <hel/math/Math.hpp>

#define MOVED_RECT_MAGIC_VALUE 0.0000099999997f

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

// https://decomp.me/scratch/KzlHP
void WorldCage::proc() {
    mIsCorrected = false;
    mIsCorrectedByMovedRect = false;
    mCorrectedDiff = hel::math::Vector2::ZERO;

    if (!mIsValid) return;

    hel::geo::Rect limitRect = getLimitRect();
    hel::math::Vector3 prevPos = m_4->prevPos();
    hel::math::Vector3 correctedPos = m_4->pos();

    if (m_9) {
        hel::geo::Rect rect = getLimitRect();
        rect.mMinY += 0.5f;
        rect.mMinX -= 0.5f;
        rect.mMaxX += 0.5f;
        rect.mMaxY -= 0.5f;

        if (!rect.isInclude(prevPos.x, prevPos.y)) return;
    }

    if (correctedPos.x < limitRect.mMinX) {
        correctedPos.x = limitRect.mMinX;

        mIsCorrected = true;

        if (!hel::math::Math::Equals(limitRect.mMinX, m_1C.mMinX, MOVED_RECT_MAGIC_VALUE))
            mIsCorrectedByMovedRect = true;
    }

    if (limitRect.mMaxX < correctedPos.x) {
        correctedPos.x = limitRect.mMaxX;

        mIsCorrected = true;

        if (!hel::math::Math::Equals(limitRect.mMaxX, m_1C.mMaxX, MOVED_RECT_MAGIC_VALUE))
            mIsCorrectedByMovedRect = true;
    }

    if (limitRect.mMinY < correctedPos.y) {
        correctedPos.y = limitRect.mMinY;

        mIsCorrected = true;

        if (!hel::math::Math::Equals(limitRect.mMinY, m_1C.mMinY, MOVED_RECT_MAGIC_VALUE))
            mIsCorrectedByMovedRect = true;
    }

    hel::math::Vector3 pos = m_4->pos();
    hel::math::Vector3 correctedDiff = correctedPos;
    correctedDiff -= pos;
    hel::math::Vector3 correctedDiffCopy = correctedDiff;
    mCorrectedDiff = correctedDiffCopy.getXY();
    m_4->setPos(correctedPos);
    m_1C = limitRect;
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
