#include "Game/Boss/KoopaStateAttackSpin.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sRunParam = {3.0f, 1.0f, 0.9f, 3.0f};
    static MR::ActorMoveParam sParamAttackSpin1st = {2.0f, 1.0f, 0.9f, 0.0f};
    static MR::ActorMoveParam sParamAttackSpin2nd = {3.0f, 1.0f, 0.9f, 0.5f};
    static MR::ActorMoveParam sParamAttackSpinBrake = {1.0f, 1.0f, 0.9f, 0.0f};
    static MR::ActorMoveParam sEndParam = {0.0f, 1.0f, 0.9f, 0.0f};
    static MR::ActorMoveParam sEvenParam = {0.0f, 1.0f, 0.95f, 0.5f};
    static const s32 sWaitToStartStep = 30;
    static const f32 sDistanceToJump = 1000.0f;
    static const s32 sRunStepMax = 120;
    static const f32 sRunWallJumpSpeed = 10.0f;
    static const f32 sStartTurnSpeed = 5.0f;
    static const f32 sWallJumpSpeed = 15.0f;
    static const s32 sSpinBrakeStep = 60;
    static const s32 sSpinAttackStepMin = 5;
    static const s32 sSpinAttackStepMax = 65;
    static const s32 sEvenStopSceneStep = 15;
    static const f32 sEvenSpeed = 30.0f;
};  // namespace

namespace NrvKoopaStateAttackSpin {
    NEW_NERVE(KoopaStateAttackSpinNrvWaitToStart, KoopaStateAttackSpin, WaitToStart);
    NEW_NERVE(KoopaStateAttackSpinNrvRun, KoopaStateAttackSpin, Run);
    NEW_NERVE(KoopaStateAttackSpinNrvStart, KoopaStateAttackSpin, Start);
    NEW_NERVE(KoopaStateAttackSpinNrvSpin, KoopaStateAttackSpin, Spin);
    NEW_NERVE(KoopaStateAttackSpinNrvEnd, KoopaStateAttackSpin, End);
    NEW_NERVE(KoopaStateAttackSpinNrvEven, KoopaStateAttackSpin, Even);
};  // namespace NrvKoopaStateAttackSpin

KoopaStateAttackSpin::KoopaStateAttackSpin(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[スピン攻撃]", pKoopa), mMaxAttacks(1), mAttacks(), mMoveParam(&::sParamAttackSpin1st),
      mSpinDelay(::sWaitToStartStep) {
}

void KoopaStateAttackSpin::init() {
    MR::addHitSensor(getHost(), "AttackSpin", ATYPE_KOOPA_ATTACK, 8, 250.0f, TVec3f(0.0f, 250.0f, 0.0f));

    initNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvStart));

    kill();
}

void KoopaStateAttackSpin::appear() {
    ActorStateBaseInterface::appear();

    MR::validateHitSensor(getHost(), "AttackSpin");

    mAttacks = 0;

    if (KoopaFunction::isKoopaLv1(getHost())) {
        mMaxAttacks = 1;
    } else if (KoopaFunction::isKoopaLv2(getHost())) {
        mMaxAttacks = 2;
    } else {
        mMaxAttacks = 3;
    }

    mMoveParam = &::sParamAttackSpin1st;

    setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvWaitToStart));
}

void KoopaStateAttackSpin::kill() {
    ActorStateBaseInterface::kill();

    MR::invalidateHitSensor(getHost(), "AttackSpin");
}

bool KoopaStateAttackSpin::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (KoopaFunction::tryKoopaPushPlayer(pSender, pReceiver)) {
        return true;
    }

    if (isNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvSpin)) && MR::isGreaterStep(this, ::sSpinAttackStepMin) &&
        MR::isLessStep(this, ::sSpinAttackStepMax) && KoopaFunction::tryKoopaAttackPlayerMaximum(pSender, pReceiver)) {
        return true;
    }

    return false;
}

bool KoopaStateAttackSpin::tryDamage(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (!MR::isMsgPlayerSpinAttack(msg) || !MR::isSensorPlayer(pSender)) {
        return false;
    }

    if (isNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvEven))) {
        return false;
    }

    MR::sendMsgEnemyAttackFlipJump(pReceiver, pSender);

    MR::tryRumblePadStrong(this, WPAD_CHAN0);

    MR::startSound(getHost(), "SE_BM_KOOPA_SPIN_EVEN");
    MR::startSound(getHost(), "SE_BV_KOOPA_GUARD");

    MR::stopSceneForDefaultHit(::sEvenStopSceneStep);

    mAttacks++;
    if (mMaxAttacks >= 2 && mAttacks >= mMaxAttacks) {
        kill();
        return true;
    }

    setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvEven));
    return true;
}

void KoopaStateAttackSpin::exeWaitToStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Wait");
        MR::zeroVelocity(getHost());
    }

    if (MR::isStep(this, mSpinDelay)) {
        setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvStart));
    }
}

void KoopaStateAttackSpin::exeRun() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Run");
    }

    if (KoopaFunction::moveAndTurnKoopaToPlayer(getHost(), ::sRunParam)) {
        return;
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sRunWallJumpSpeed);
    }

    if (MR::isNearPlayer(getHost(), ::sDistanceToJump) || MR::isGreaterStep(this, ::sRunStepMax)) {
        if (MR::calcGravitySpeed(getHost()) >= 0.0f) {
            setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvStart));
        }
    }
}

void KoopaStateAttackSpin::exeStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "SpinStart");
        MR::zeroVelocity(getHost());
    }

    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->mFront, ::sStartTurnSpeed);

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvSpin));
    }
}

void KoopaStateAttackSpin::exeSpin() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Spin");
        MR::zeroVelocity(getHost());
    }

    if (MR::isLessStep(this, ::sSpinBrakeStep)) {
        KoopaFunction::moveAndTurnKoopaToPlayer(getHost(), *mMoveParam);
    } else {
        KoopaFunction::moveAndTurnKoopaToPlayer(getHost(), ::sParamAttackSpinBrake);
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sWallJumpSpeed);
    }

    if (MR::isActionEnd(getHost())) {
        mAttacks++;

        if (!MR::isPlayerDamaging() && mAttacks < mMaxAttacks) {
            mMoveParam = &::sParamAttackSpin2nd;
            setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvStart));
        } else {
            setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvEnd));
        }
    }
}

void KoopaStateAttackSpin::exeEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "SpinEnd");
    }

    KoopaFunction::moveAndTurnKoopaToPlayer(getHost(), ::sEndParam);

    if (MR::isActionEnd(getHost())) {
        MR::zeroVelocity(getHost());
        kill();
    }
}

void KoopaStateAttackSpin::exeEven() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "SpinEven");
        MR::calcVecFromPlayerH(&getHost()->mVelocity, getHost());
        MR::scaleVelocity(getHost(), 30.0f);
    }

    KoopaFunction::moveAndTurnKoopaToPlayer(getHost(), ::sEvenParam);

    if (MR::isActionEnd(getHost())) {
        if (!MR::isPlayerDamaging() && mAttacks < mMaxAttacks) {
            mMoveParam = &::sParamAttackSpin2nd;
            setNerve(GET_NERVE(KoopaStateAttackSpin, KoopaStateAttackSpinNrvSpin));
        } else {
            kill();
        }
    }
}

KoopaStateAttackSpin::~KoopaStateAttackSpin() {
}
