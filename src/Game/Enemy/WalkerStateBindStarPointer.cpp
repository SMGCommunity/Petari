#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/StarPointerUtil.hpp"

namespace {
    static const s32 sPointCanceBindTime = 5;
};  // namespace

namespace NrvWalkerStateBindStarPointer {
    NEW_NERVE(WalkerStateBindStarPointerNrvBind, WalkerStateBindStarPointer, Bind);
};  // namespace NrvWalkerStateBindStarPointer

WalkerStateBindStarPointer::WalkerStateBindStarPointer(LiveActor* pHost, AnimScaleController* pController)
    : ActorStateBase("歩行型スターポインタ拘束", pHost), mScaleController(pController), mUpdateCounter(0), mHasEffect(false) {
    initNerve(GET_NERVE(WalkerStateBindStarPointer, WalkerStateBindStarPointerNrvBind));

    if (!MR::isRegisteredEffect(pHost, "Touch")) {
        mHasEffect = true;
        MR::addEffect(pHost, "PointerTouch");
    }
}

void WalkerStateBindStarPointer::appear() {
    ActorStateBaseInterface::appear();
    setNerve(GET_NERVE(WalkerStateBindStarPointer, WalkerStateBindStarPointerNrvBind));
}

void WalkerStateBindStarPointer::kill() {
    ActorStateBaseInterface::kill();
    if (mScaleController != nullptr) {
        mScaleController->startAnim();
    }

    MR::deleteEffect(getHost(), mHasEffect ? "PointerTouch" : "Touch");
    if (MR::isExistBck(getHost(), nullptr)) {
        MR::setBckRate(getHost(), 1.0f);
    }
}

bool WalkerStateBindStarPointer::tryStartPointBind() const {
    return MR::isStarPointerPointing2POnPressButton(getHost(), "弱", true, false);
}

void WalkerStateBindStarPointer::exeBind() {
    if (MR::isFirstStep(this)) {
        MR::startDPDHitSound();
        mUpdateCounter = 0;
        MR::emitEffect(getHost(), mHasEffect ? "PointerTouch" : "Touch");
        if (MR::isExistBck(getHost(), nullptr)) {
            MR::setBckRate(getHost(), 0.0f);
        }

        if (mScaleController != nullptr) {
            mScaleController->startDpdHitVibration();
        }
    }

    MR::startDPDFreezeLevelSound(getHost());
    MR::zeroVelocity(getHost());
    if (MR::isStarPointerPointing2POnPressButton(getHost(), "弱", true, false)) {
        mUpdateCounter = 0;
    } else {
        mUpdateCounter++;
    }

    if (mUpdateCounter > ::sPointCanceBindTime) {
        kill();
    }
}
