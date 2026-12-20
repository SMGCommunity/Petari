#include "Game/Boss/KoopaStateAttackShockWave.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const f32 sJumpSpeed1st = 50.0f;
    static const f32 sJumpSpeed = 40.0f;
    static const f32 sJumpSpeedVs3 = 40.0f;
    static const f32 sJumpGravity = 1.5f;
    static const f32 sJumpGravityVs3 = 2.0f;
    static const f32 sJumpTurnSpeedVs3 = 3.0f;
    static const s32 sLandStep = 15;
    static const s32 sLandStepVs2 = 10;
    static const s32 sLandStepVs3 = 10;
    static const s32 sLandStepVs3Angry = 5;
};  // namespace

namespace NrvKoopaStateAttackShockWave {
    NEW_NERVE(KoopaStateAttackShockWaveNrvJumpStart, KoopaStateAttackShockWave, JumpStart);
    NEW_NERVE(KoopaStateAttackShockWaveNrvJump, KoopaStateAttackShockWave, Jump);
    NEW_NERVE(KoopaStateAttackShockWaveNrvJumpFast, KoopaStateAttackShockWave, Jump);
    NEW_NERVE(KoopaStateAttackShockWaveNrvLand, KoopaStateAttackShockWave, Land);
};  // namespace NrvKoopaStateAttackShockWave

KoopaStateAttackShockWave::KoopaStateAttackShockWave(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[衝撃波攻撃]", pKoopa), mMaxAttacks(1), mAttacks(), mJumpVelocity(::sJumpSpeed), mGravity(::sJumpGravity),
      mJumpDelay(::sLandStep) {
}

void KoopaStateAttackShockWave::init() {
    initNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJumpStart));
    kill();
}

void KoopaStateAttackShockWave::appear() {
    ActorStateBaseInterface::appear();
    mAttacks = 0;

    MR::validateHitSensor(getHost(), "AttackHipDrop");

    if (KoopaFunction::isKoopaVs1(getHost())) {
        if (KoopaFunction::isKoopaLv3(getHost())) {
            mMaxAttacks = 3;
        } else if (KoopaFunction::isKoopaLv2(getHost())) {
            mMaxAttacks = 2;
        } else {
            mMaxAttacks = 1;
        }

        mJumpVelocity = ::sJumpSpeed;
        mGravity = ::sJumpGravity;
        mJumpDelay = ::sLandStep;
    } else if (KoopaFunction::isKoopaVs2(getHost())) {
        if (KoopaFunction::isKoopaLv3(getHost())) {
            mMaxAttacks = 5;
        } else {
            mMaxAttacks = 3;
        }

        mJumpVelocity = ::sJumpSpeed;
        mGravity = ::sJumpGravity;
        mJumpDelay = ::sLandStepVs2;
    } else {
        if (KoopaFunction::isKoopaLv1(getHost())) {
            mMaxAttacks = 3;

            if (KoopaFunction::isKoopaAngry(getHost())) {
                mJumpVelocity = ::sJumpSpeedVs3;
                mGravity = ::sJumpGravityVs3;
                mJumpDelay = ::sLandStepVs3Angry;
            } else {
                mJumpVelocity = ::sJumpSpeed;
                mGravity = ::sJumpGravity;
                mJumpDelay = ::sLandStepVs2;
            }
        } else {
            mJumpVelocity = ::sJumpSpeedVs3;
            mGravity = ::sJumpGravityVs3;

            if (KoopaFunction::isKoopaAngry(getHost())) {
                mMaxAttacks = 5;
                mJumpDelay = ::sLandStepVs3Angry;
            } else {
                mMaxAttacks = 3;
                mJumpDelay = ::sLandStepVs3;
            }
        }
    }

    setNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJumpStart));
}

void KoopaStateAttackShockWave::kill() {
    MR::invalidateHitSensor(getHost(), "AttackHipDrop");

    ActorStateBaseInterface::kill();
}

bool KoopaStateAttackShockWave::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if ((isNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJump)) ||
         isNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJumpFast))) &&
        MR::isSensor(pSender, "AttackHipDrop") && MR::sendMsgEnemyAttackMaximum(pReceiver, pSender)) {
        return true;
    }

    if (KoopaFunction::tryKoopaPushPlayer(pSender, pReceiver)) {
        return true;
    }

    if (KoopaFunction::tryKoopaBodyAttackPlayer(pSender, pReceiver)) {
        return true;
    }

    return KoopaFunction::tryKoopaAttackMapObj(pSender, pReceiver);
}

void KoopaStateAttackShockWave::exeJumpStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "ShockWaveJumpStart");
    }

    if (MR::isBckStopped(getHost())) {
        setNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJump));
    }
}

void KoopaStateAttackShockWave::exeJump() {
    if (MR::isFirstStep(this)) {
        if (mAttacks == mMaxAttacks - 1) {
            MR::startAction(getHost(), "ShockWaveJump3rd");
        } else if (isNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJumpFast))) {
            MR::startAction(getHost(), "JumpFast");
        } else {
            MR::startAction(getHost(), "ShockWaveJump");
        }

        MR::startSound(getHost(), "SE_BM_KOOPA_JUMP");

        if (mAttacks == 0) {
            MR::setVelocityJump(getHost(), ::sJumpSpeed1st);
        } else {
            MR::setVelocityJump(getHost(), mJumpVelocity);
        }
    }

    MR::addVelocityToGravity(getHost(), mGravity);

    if (KoopaFunction::isKoopaVs3(getHost()) && KoopaFunction::isKoopaLv3(getHost())) {
        MR::turnDirectionToPlayerDegree(getHost(), KoopaFunction::getKoopaFrontPtr(getHost()), ::sJumpTurnSpeedVs3);
    }

    if (!MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body")) && MR::isOnGround(getHost())) {
        MR::tryRumblePadAndCameraDistanceMiddle(getHost(), 1500.0f, 2500.0f, 2000.0f);
        MR::shakeCameraWeak();

        MR::startSound(getHost(), "SE_BM_KOOPA_LAND");

        KoopaFunction::emitKoopaShockWave(getHost());

        getHost()->mVelocity.zero();

        setNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvLand));
    }
}

void KoopaStateAttackShockWave::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "ShockWaveLand");
    }

    if (MR::isStep(this, mJumpDelay) && ++mAttacks < mMaxAttacks) {
        setNerve(GET_NERVE(KoopaStateAttackShockWave, KoopaStateAttackShockWaveNrvJumpFast));
    } else if (MR::isActionEnd(getHost())) {
        kill();
    }
}

KoopaStateAttackShockWave::~KoopaStateAttackShockWave() {
}
