#include "Game/Boss/KoopaStateDamageEscape.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sEscapeStartParam = {1.8f, 1.5f, 0.95f, 3.0f};
    static MR::ActorMoveParam sEscapeRunParamLv1 = {7.0f, 1.5f, 0.8f, 0.0f};
    static MR::ActorMoveParam sEscapeRunParamLv2 = {7.0f, 1.5f, 0.8f, 0.2f};
    static MR::ActorMoveParam sEscapeRunParamLv3 = {7.0f, 1.5f, 0.8f, 0.4f};
    static MR::ActorSightParam sEscapeFindSight = {1500.0f, 60.0f, 30.0f};
    static MR::ActorMoveParam sEscapeFindParam = {0.0f, 1.0f, 0.9f, 0.0f};
    static MR::ActorMoveParam sEscapeEndParam = {0.0f, 1.0f, 0.95f, 0.0f};
    static MR::ActorMoveParam sDamageTailRunParamVs1Lv1 = {0.8f, 1.5f, 0.8f, 0.0f};
    static MR::ActorMoveParam sDamageTailRunParam = {6.0f, 1.5f, 0.8f, 0.0f};
    static MR::ActorMoveParam sDamageTailRunParamLv3 = {8.0f, 1.5f, 0.8f, 0.0f};
    static MR::ActorMoveParam sDamageTailRunFinalParam = {13.0f, 3.0f, 0.8f, 0.0f};
    static MR::ActorMoveParam sDamageTailRunEndParam = {0.0f, 1.0f, 0.98f, 0.0f};
    static const f32 sEscapeStartJumpSpeed = 80.0f;
    // static const s32 sEscapeStartStepToValid = _;
    // static const s32 sEscapeStopSceneStep = _;
    static const s32 sEscapeStepVs1Lv1 = 900;
    static const s32 sEscapeStep = 600;
    static const f32 sEscapeRunWallJumpSpeed = 15.0f;
    static const s32 sDamageTailStep = 600;
    static const s32 sDamageTailStepFinal = 480;
    static const s32 sDamageTailRunStartBreakStep = 40;
    static const f32 sDamageTailRunStartSpeed = 40.0f;
    static const f32 sDamageTailWallJumpSpeed = 15.0f;
    static const s32 sDamageTailRunEndRecoverStep = 105;
    static const f32 sDamageTailTurnDegree = 0.1f;
    // static const s32 sDamageTailStopSceneStep = _;
    // static const s32 sDamageTailStepToInvalid = _;
    // static const s32 sDownStep = _;
    // static const s32 sDownStepVs3Angry = _;
    static const s32 sDownStopSceneStep = 5;
    // static const f32 sDownFrontSpeed = _;
    static const f32 sDownFlyUpSpeed = 40.0f;
    static const f32 sDownFlyUpSpeedLv3 = 60.0f;
    static const f32 sDownGravity = 2.0f;
    // static const f32 sJumpFrontSpeed = _;
    // static const f32 sJumpFlyUpSpeed = _;
    // static const f32 sJumpGravity = _;
    // static const s32 sLandStepVs3Lv3 = _;
};  // namespace

namespace NrvKoopaStateDamageEscape {
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeStart, KoopaStateDamageEscape, EscapeStart);
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeStartLoop, KoopaStateDamageEscape, EscapeStartLoop);
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeStartLand, KoopaStateDamageEscape, EscapeStartLand);
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeRun, KoopaStateDamageEscape, EscapeRun);
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeFind, KoopaStateDamageEscape, EscapeFind);
    NEW_NERVE(KoopaStateDamageEscapeNrvEscapeEnd, KoopaStateDamageEscape, EscapeEnd);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRunStart, KoopaStateDamageEscape, DamageTailRunStart);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRunStartFinal, KoopaStateDamageEscape, DamageTailRunStart);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRun, KoopaStateDamageEscape, DamageTailRun);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRunFinal, KoopaStateDamageEscape, DamageTailRun);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRunEnd, KoopaStateDamageEscape, DamageTailRunEnd);
    NEW_NERVE(KoopaStateDamageEscapeNrvDamageTailRunEndFinal, KoopaStateDamageEscape, DamageTailRunEnd);
    NEW_NERVE(KoopaStateDamageEscapeNrvDown, KoopaStateDamageEscape, Down);
    NEW_NERVE(KoopaStateDamageEscapeNrvDownLand, KoopaStateDamageEscape, DownLand);
    NEW_NERVE(KoopaStateDamageEscapeNrvDownEnd, KoopaStateDamageEscape, DownEnd);
};  // namespace NrvKoopaStateDamageEscape

KoopaStateDamageEscape::KoopaStateDamageEscape(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[逃走]", pKoopa), mEscapeTime(-1), mMaxEscapeTime(-1), _18(-1), mIsTurnClockwise(), mIsLastHit(),
      mEscapeRunParam(&::sEscapeRunParamLv1), mDamageTailRunParam(&::sDamageTailRunParam), mMaxRunFrames(::sDamageTailStep),
      mRotateVelocity(::sDamageTailRunStartSpeed), mJumpAwayVelocity(::sDownFlyUpSpeed) {
}

void KoopaStateDamageEscape::init() {
    initNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeStart));

    KoopaFunction::initKoopaCamera(getHost(), "逃走開始");
    KoopaFunction::initKoopaCamera(getHost(), "逃走");
    KoopaFunction::initKoopaCamera(getHost(), "逃走（尻尾ダメージ）");
    KoopaFunction::initKoopaCamera(getHost(), "逃走ダウン");

    kill();
}

void KoopaStateDamageEscape::appear() {
    ActorStateBaseInterface::appear();

    KoopaFunction::endKoopaCamera(getHost(), "逃走開始", false);
    MR::validateHitSensor(getHost(), "ReceiverTail");
    MR::validateHitSensor(getHost(), "ReceiverTailTop");

    mEscapeTime = 0;
    mMaxRunFrames = ::sDamageTailStep;

    KoopaFunction::changeBgmStateEscape();

    if (KoopaFunction::isKoopaLv1(getHost())) {
        mEscapeRunParam = &::sEscapeRunParamLv1;
        mRotateVelocity = 0.0f;

        if (KoopaFunction::isKoopaVs1(getHost())) {
            mDamageTailRunParam = &::sDamageTailRunParamVs1Lv1;
            mMaxEscapeTime = ::sEscapeStepVs1Lv1;
        } else {
            mMaxEscapeTime = ::sEscapeStep;
            mDamageTailRunParam = &::sDamageTailRunParamLv3;
        }

        mJumpAwayVelocity = ::sDownFlyUpSpeed;
    } else if (KoopaFunction::isKoopaLv2(getHost())) {
        mMaxEscapeTime = ::sEscapeStep;
        mEscapeRunParam = &::sEscapeRunParamLv2;
        mRotateVelocity = ::sDamageTailRunStartSpeed;
        mDamageTailRunParam = &::sDamageTailRunParam;
        mJumpAwayVelocity = ::sDownFlyUpSpeed;
    } else {
        mMaxEscapeTime = ::sEscapeStep;
        mEscapeRunParam = &::sEscapeRunParamLv3;
        mRotateVelocity = ::sDamageTailRunStartSpeed;
        mDamageTailRunParam = &::sDamageTailRunParamLv3;
        mJumpAwayVelocity = ::sDownFlyUpSpeedLv3;
    }

    if (KoopaFunction::isKoopaVs1(getHost()) || KoopaFunction::isKoopaVs2(getHost())) {
        if (KoopaFunction::isKoopaLv3(getHost())) {
            mIsLastHit = true;
        } else {
            mIsLastHit = false;
        }
    } else {
        if (KoopaFunction::isKoopaAngry(getHost())) {
            mIsLastHit = true;
        } else {
            mIsLastHit = false;
        }
    }

    setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeStart));
}

void KoopaStateDamageEscape::kill() {
    KoopaFunction::changeBgmStateNormal(120);

    ActorStateBaseInterface::kill();

    KoopaFunction::endKoopaCamera(getHost(), "逃走", false);
    KoopaFunction::endKoopaCamera(getHost(), "逃走（尻尾ダメージ）", false);
    KoopaFunction::endKoopaCamera(getHost(), "逃走ダウン", false);

    MR::invalidateHitSensor(getHost(), "ReceiverTail");
    MR::invalidateHitSensor(getHost(), "ReceiverTailTop");
    MR::invalidateHitSensor(getHost(), "DamageEscapeBody");
    MR::invalidateHitSensor(getHost(), "DamageEscapePush");
}

void KoopaStateDamageEscape::startDamageReverse() {
    KoopaFunction::startKoopaSpinHitBlow(getHost());
    KoopaFunction::changeBgmStateDamageTail();
    setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart));
}

bool KoopaStateDamageEscape::isDownEnd() const {
    if ((KoopaFunction::isKoopaVs1(getHost()) || KoopaFunction::isKoopaVs2(getHost())) && KoopaFunction::isKoopaLv3(getHost()) &&
        isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDown)) && MR::isGreaterStep(this, 45)) {
        return true;
    }

    if (KoopaFunction::isKoopaVs3(getHost()) && KoopaFunction::isKoopaAngry(getHost()) &&
        isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDown))) {
        if ((KoopaFunction::isKoopaLv1(getHost()) || KoopaFunction::isKoopaLv2(getHost())) && MR::isGreaterStep(this, 45)) {
            return true;
        }

        if (KoopaFunction::isKoopaLv3(getHost()) && MR::isGreaterStep(this, 20)) {
            return true;
        }
    }

    return isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDownEnd));
}

bool KoopaStateDamageEscape::tryDamage(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if ((!MR::isMsgPlayerSpinAttack(msg) || !MR::isSensorPlayer(pSender)) && !MR::isMsgToEnemyAttackBlow(msg)) {
        return false;
    }

    if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeRun)) ||
        isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeFind)) ||
        isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeEnd))) {
        KoopaFunction::startKoopaSpinHitBlow(getHost());
        KoopaFunction::changeBgmStateDamageTail();
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart));

        return true;
    }

    if (MR::isSensor(pReceiver, "DamageEscapeBody")) {
        if ((isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart)) && MR::isGreaterStep(this, 60)) ||
            isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun)) ||
            (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEnd)) && MR::isLessStep(this, 60)) ||
            isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunFinal)) ||
            (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEndFinal)) && MR::isLessStep(this, 60))) {
            MR::tryRumblePadVeryStrong(this, WPAD_CHAN0);
            MR::startSpinHitSound(getHost());
            MR::startBlowHitSound(getHost());
            MR::startSound(getHost(), "SE_BM_KOOPA_DAMAGE_L");

            if (mIsLastHit && (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart)) ||
                               isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun)) ||
                               isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEnd)))) {
                mDamageTailRunParam = &::sDamageTailRunFinalParam;
                mMaxRunFrames = ::sDamageTailStepFinal;

                MR::startSystemSE("SE_SY_VS_BOSS_DAMAGE_2");
                MR::startSound(getHost(), "SE_BV_KOOPA_FLIP_DAMAGE_M");
                MR::stopSceneForDefaultHit(10);

                setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStartFinal));

                return true;
            }

            KoopaFunction::changeBgmStateFlyAway();

            if (mIsLastHit && (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunFinal)) ||
                               isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEndFinal)))) {
                MR::startSystemSE("SE_SY_VS_BOSS_LAST_HIT");
                MR::startSystemSE("SE_SY_VS_KOOPA_LAST_HIT");
                MR::startSound(getHost(), "SE_BV_KOOPA_FLIP_DAMAGE_L");
            } else {
                MR::startSystemSE("SE_SY_VS_BOSS_DAMAGE_3");
                MR::startSound(getHost(), "SE_BV_KOOPA_FLIP_DAMAGE_M");
            }

            MR::stopSceneForDefaultHit(20);
            setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDown));

            return true;
        }
    }

    return false;
}

bool KoopaStateDamageEscape::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isSensorPlayer(pReceiver)) {
        if ((isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeRun)) ||
             (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun))) &&
                 !(KoopaFunction::isKoopaVs1(getHost()) && KoopaFunction::isKoopaLv1(getHost())) ||
             isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunFinal))) &&
            MR::isSensor(pSender, "DamageEscapePush") && MR::isSensorPlayer(pReceiver) && MR::sendMsgEnemyAttackFlipMaximum(pReceiver, pSender)) {
            return true;
        }

        if (KoopaFunction::tryKoopaPushPlayer(pSender, pReceiver)) {
            return true;
        }

        if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeRun)) &&
            KoopaFunction::tryKoopaShellAttackPlayer(pSender, pReceiver)) {
            return true;
        }
    }

    if (MR::isSensor(pSender, "DamageEscapePush") && KoopaFunction::tryKoopaAttackMapObj(pSender, pReceiver)) {
        return true;
    }

    return false;
}

void KoopaStateDamageEscape::exeEscapeStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeRunStart");
        MR::setVelocityJump(getHost(), ::sEscapeStartJumpSpeed);

        KoopaFunction::startKoopaCamera(getHost(), "逃走開始");
        KoopaFunction::startBreakKoopaTailThorn(getHost());

        MR::startSound(getHost(), "SE_BM_KOOPA_BURN");
        MR::startSound(getHost(), "SE_BV_KOOPA_BURN_START");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sEscapeStartParam);

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeStartLoop));
    }
}

void KoopaStateDamageEscape::exeEscapeStartLoop() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeRunStartLoop");
    }

    if (!KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sEscapeStartParam) && MR::isBindedGround(getHost())) {
        MR::tryRumblePadAndCameraDistanceStrong(getHost(), 800.0f, 1200.0f, 2000.0f);
        MR::startSound(getHost(), "SE_BM_KOOPA_LAND");

        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeStartLand));
    }
}

void KoopaStateDamageEscape::exeEscapeStartLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeRunStartLand");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sEscapeStartParam);

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeRun));
    }
}

void KoopaStateDamageEscape::exeEscapeRun() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeRun");
        KoopaFunction::startKoopaCamera(getHost(), "逃走");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), *mEscapeRunParam);

    mEscapeTime++;

    if (mEscapeTime >= mMaxEscapeTime) {
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeEnd));
        return;
    }

    if (KoopaFunction::isKoopaSightPlayer(getHost(), ::sEscapeFindSight)) {
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeFind));
        return;
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sEscapeRunWallJumpSpeed);
        return;
    }
}

void KoopaStateDamageEscape::exeEscapeFind() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeTurn");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sEscapeFindParam);

    mEscapeTime++;

    if (MR::isActionEnd(getHost())) {
        TVec3f* front = KoopaFunction::getKoopaFrontPtr(getHost());
        front->x *= -1.0f;
        front->y *= -1.0f;
        front->z *= -1.0f;

        MR::startAction(getHost(), "EscapeTurnEnd");
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvEscapeRun));
    }
}

void KoopaStateDamageEscape::exeEscapeEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "EscapeEnd");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sEscapeEndParam);

    if (MR::isActionEnd(getHost())) {
        KoopaFunction::startRecoverKoopaTailThorn(getHost());
        kill();
    }
}

void KoopaStateDamageEscape::exeDamageTailRunStart() {
    if (MR::isFirstStep(this)) {
        if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart))) {
            MR::startAction(getHost(), "DamageTailRunStart");
        } else {
            MR::startAction(getHost(), "DamageTailRunFastStart");
        }

        MR::calcVecFromPlayerH(KoopaFunction::getKoopaFrontPtr(getHost()), getHost());

        MR::setVelocity(getHost(), KoopaFunction::getKoopaFront(getHost()) * mRotateVelocity);

        KoopaFunction::startKoopaCamera(getHost(), "逃走（尻尾ダメージ）");

        MR::invalidateHitSensor(getHost(), "ReceiverTail");
        MR::invalidateHitSensor(getHost(), "ReceiverTailTop");
        MR::validateHitSensor(getHost(), "DamageEscapeBody");
        MR::validateHitSensor(getHost(), "DamageEscapePush");
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sDamageTailWallJumpSpeed);
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), *mDamageTailRunParam);
    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_SWOON");

    if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart))) {
        MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_TAIL_RUN");
    } else {
        MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_TAIL_RUN_FAST");
    }

    if (MR::isStep(this, ::sDamageTailRunStartBreakStep)) {
        KoopaFunction::startBreakKoopaArmor(getHost());
    }

    if (MR::isActionEnd(getHost())) {
        if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunStart))) {
            setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun));
        } else {
            setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunFinal));
        }
    }
}

void KoopaStateDamageEscape::exeDamageTailRun() {
    if (MR::isFirstStep(this)) {
        if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun))) {
            MR::startAction(getHost(), "DamageTailRun");
        } else {
            MR::startAction(getHost(), "DamageTailRunFast");
        }

        mIsTurnClockwise = MR::isHalfProbability();
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sDamageTailWallJumpSpeed);
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), *mDamageTailRunParam);
    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_SWOON");

    if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun))) {
        MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_TAIL_RUN");
    } else {
        MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_TAIL_RUN_FAST");
    }

    if (mIsTurnClockwise) {
        MR::rotateVecDegree(KoopaFunction::getKoopaFrontPtr(getHost()), -getHost()->mGravity, ::sDamageTailTurnDegree);
    } else {
        MR::rotateVecDegree(KoopaFunction::getKoopaFrontPtr(getHost()), -getHost()->mGravity, -::sDamageTailTurnDegree);
    }

    if (MR::isStep(this, mMaxRunFrames)) {
        if (isNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRun))) {
            setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEnd));
        } else {
            setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDamageTailRunEndFinal));
        }
    }
}

void KoopaStateDamageEscape::exeDamageTailRunEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "DamageTailRunEnd");
    }

    KoopaFunction::escapeKoopaFromPlayer(getHost(), ::sDamageTailRunEndParam);

    if (MR::isStep(this, ::sDamageTailRunEndRecoverStep)) {
        KoopaFunction::startRecoverKoopaArmor(getHost());
        KoopaFunction::startRecoverKoopaTailThorn(getHost());
    }

    if (MR::isActionEnd(getHost())) {
        MR::zeroVelocity(getHost());
        kill();
    }
}

void KoopaStateDamageEscape::exeDown() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Down");
        MR::setVelocityJumpAwayFromPlayer(getHost(), 35.0f, mJumpAwayVelocity);
        KoopaFunction::startKoopaCamera(getHost(), "逃走ダウン");
        MR::emitEffect(getHost(), "DownSmoke");
    }

    MR::addVelocityToGravity(getHost(), ::sDownGravity);

    TVec3f velocity = getHost()->mVelocity;
    MR::vecKillElement(velocity, getHost()->mGravity, &velocity);

    if (!MR::isNearZero(velocity)) {
        MR::normalize(&velocity);
        KoopaFunction::getKoopaFrontPtr(getHost())->set(-velocity);
    }

    if (!MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body")) && !MR::isFirstStep(this) && MR::isBindedGround(getHost())) {
        MR::tryRumblePadAndCameraDistanceStrong(getHost(), 1500.0f, 2000.0f, 2000.0f);
        MR::startSound(getHost(), "SE_BM_KOOPA_LAND");

        if (!MR::sendMsgToBindedSensor(ACTMES_KOOPA_PLATE_DAMAGE, KoopaFunction::getKoopaMessageSensor(getHost()))) {
            if (MR::sendMsgToBindedSensor(ACTMES_KOOPA_HIP_DROP_ATTACK, getHost(), getHost()->getSensor("Body"))) {
                MR::stopScene(::sDownStopSceneStep);
                return;
            }
        }

        MR::emitEffect(getHost(), "DownSmoke");
        MR::zeroVelocity(getHost());

        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDownLand));
    }
}

void KoopaStateDamageEscape::exeDownLand() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::changeBgmStateNormal(120);
        MR::startAction(getHost(), "DownLand");

        if (KoopaFunction::isKoopaVs3(getHost()) && !KoopaFunction::isKoopaLv3(getHost()) && !KoopaFunction::isKoopaAngry(getHost())) {
            MR::appearStarPieceToDirection(getHost(), getHost()->mPosition, -getHost()->mGravity, 10, 50.0f, 60.0f, false);
            MR::startSound(getHost(), "SE_OJ_STAR_PIECE_BURST");
        }
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaStateDamageEscape, KoopaStateDamageEscapeNrvDownEnd));
    }
}

void KoopaStateDamageEscape::exeDownEnd() {
}
