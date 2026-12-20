#include "Game/Boss/KoopaStateJumpAway.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const f32 sJumpFrontSpeed = 20.0f;
    static const f32 sJumpFlyUpSpeed = 35.0f;
    static const f32 sJumpGravity = 1.0f;
    static const s32 sLandStepVs3Lv3 = 30;
};  // namespace

namespace NrvKoopaStateJumpAway {
    NEW_NERVE(KoopaStateJumpAwayNrvJumpStart, KoopaStateJumpAway, JumpStart);
    NEW_NERVE(KoopaStateJumpAwayNrvJump, KoopaStateJumpAway, Jump);
    NEW_NERVE(KoopaStateJumpAwayNrvLand, KoopaStateJumpAway, Land);
};  // namespace NrvKoopaStateJumpAway

KoopaStateJumpAway::KoopaStateJumpAway(Koopa* pKoopa) : ActorStateBase< Koopa >("State[ジャンプで離れる]", pKoopa) {
}

void KoopaStateJumpAway::init() {
    initNerve(GET_NERVE(KoopaStateJumpAway, KoopaStateJumpAwayNrvJumpStart));

    kill();
}

void KoopaStateJumpAway::appear() {
    ActorStateBaseInterface::appear();

    setNerve(GET_NERVE(KoopaStateJumpAway, KoopaStateJumpAwayNrvJumpStart));
}

void KoopaStateJumpAway::exeJumpStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "JumpAwayStart");

        MR::zeroVelocity(getHost());
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaStateJumpAway, KoopaStateJumpAwayNrvJump));
    }
}

void KoopaStateJumpAway::exeJump() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "JumpAway");

        MR::setVelocity(getHost(), KoopaFunction::getKoopaFront(getHost()) * -::sJumpFrontSpeed);
        MR::addVelocityJump(getHost(), ::sJumpFlyUpSpeed);

        MR::startSound(getHost(), "SE_BM_KOOPA_JUMP");
        MR::startSound(getHost(), "SE_BV_KOOPA_JUMP");
    }

    MR::addVelocityToGravity(getHost(), ::sJumpGravity);
    TVec3f newFront = getHost()->mVelocity;
    MR::vecKillElement(newFront, getHost()->mGravity, &newFront);

    if (!MR::isNearZero(newFront)) {
        MR::normalize(&newFront);

        KoopaFunction::getKoopaFrontPtr(getHost())->set(-newFront);
    }

    if (!MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body")) && !MR::isFirstStep(this) &&
        getHost()->mVelocity.dot(getHost()->mGravity) >= 0.0f && MR::isBindedGround(getHost())) {
        MR::tryRumblePadAndCameraDistanceStrong(getHost(), 1500.0f, 2000.0f, 2000.0f);
        MR::startSound(getHost(), "SE_BM_KOOPA_LAND");

        MR::zeroVelocity(getHost());

        setNerve(GET_NERVE(KoopaStateJumpAway, KoopaStateJumpAwayNrvLand));
    }
}

void KoopaStateJumpAway::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "JumpAwayLand");
    }

    if (KoopaFunction::isKoopaVs3(getHost()) && KoopaFunction::isKoopaLv3(getHost()) && MR::isGreaterStep(this, ::sLandStepVs3Lv3)) {
        kill();
    } else if (MR::isActionEnd(getHost())) {
        kill();
    }
}

KoopaStateJumpAway::~KoopaStateJumpAway() {
}
