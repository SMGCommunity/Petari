#include "Game/Boss/PoltaBattleLv1.hpp"
#include "Game/Boss/Polta.hpp"
#include "Game/Boss/PoltaActionBase.hpp"
#include "Game/Boss/PoltaFunction.hpp"
#include "Game/Boss/PoltaStateGenerateRock.hpp"
#include "Game/Boss/PoltaStateGroundRockAttack.hpp"
#include "Game/Boss/PoltaStateStagger.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorStateUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const f32 sFrontVecBlendRate = 0.4f;
    static const f32 sUpVecBlendRate = 0.2f;
    static const s32 sMaxHP = 3;
    static const s32 sWaitTime = 90;
    // sActionPattern
    static const s32 sGenerateGroundRockTiming = 2;
    static const s32 sBgmStateStagger = 2;
    static const s32 sBgmStateStaggerChangeFrames = 60;
    static const s32 sBgmStateNormal = 1;
    static const s32 sBgmStateNormalChangeFrames = 90;
};  // namespace

namespace NrvPoltaBattleLv1 {
    NEW_NERVE(PoltaBattleLv1NrvWait, PoltaBattleLv1, Wait);
    NEW_NERVE(PoltaBattleLv1NrvGenerateGroundRock, PoltaBattleLv1, GenerateGroundRock);
    NEW_NERVE(PoltaBattleLv1NrvGenerateRock, PoltaBattleLv1, GenerateRock);
    NEW_NERVE(PoltaBattleLv1NrvDamageBody, PoltaBattleLv1, DamageBody);
    NEW_NERVE(PoltaBattleLv1NrvBreakBody, PoltaBattleLv1, BreakBody);
    NEW_NERVE_ONEND(PoltaBattleLv1NrvStagger, PoltaBattleLv1, Stagger, Stagger);
    NEW_NERVE(PoltaBattleLv1NrvDamageCore, PoltaBattleLv1, DamageCore);
};  // namespace NrvPoltaBattleLv1

PoltaBattleLv1::PoltaBattleLv1(Polta* pPolta) : PoltaActionBase("ポルタ1戦目", pPolta), mPoltaHP(::sMaxHP), mGenerateRockTiming() {
    initNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait));
    mStateStagger = new PoltaStateStagger(pPolta);
    mStateGroundRockAttack = new PoltaStateGroundRockAttack(pPolta);
    mStateGroundRockAttack->mRockCount = 4;
    mStateGenerateRock = new PoltaStateGenerateRock(pPolta);
    mStateGenerateRock->mMaxIndexIntoPattern = 5;
    mStateGenerateRock->mEndDelayStep = 120;
}

void PoltaBattleLv1::appear() {
    if (MR::isDead(getHost())) {
        getHost()->makeActorAppeared();
    }

    ActorStateBaseInterface::appear();
    mPoltaHP = ::sMaxHP;
    PoltaFunction::setBodyHP(getHost(), ::sMaxHP);
    PoltaFunction::killLeftArm(getHost());
    PoltaFunction::killRightArm(getHost());
    setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait));
    mGenerateRockTiming = 0;
    PoltaFunction::emitEffectShadow(getHost());
}

void PoltaBattleLv1::control() {
    getHost()->updatePose(::sUpVecBlendRate, ::sFrontVecBlendRate);
    if (isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait)) || isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvGenerateGroundRock)) ||
        isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvGenerateRock)) || isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvDamageBody)) ||
        isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvBreakBody))) {
        MR::startLevelSound(getHost(), "SE_BM_LV_POLTA_IN_BATTLE_ROCK");
    } else if (isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvStagger)) || isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvDamageCore))) {
        MR::startLevelSound(getHost(), "SE_BM_LV_POLTA_CORE_ESCAPE");
    }
}

void PoltaBattleLv1::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if ((!isEnableScream() || !PoltaFunction::attackScreamSensor(getHost(), pSender, pReceiver)) && isEnableSensor(pSender)) {
        if (MR::isSensorPlayer(pReceiver)) {
            if (!MR::sendMsgEnemyAttackStrong(pReceiver, pSender)) {
                MR::sendMsgPush(pReceiver, pSender);
            }
            return;
        }
        MR::sendMsgPush(pReceiver, pSender);
    }
}

bool PoltaBattleLv1::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return !isEnableSensor(pReceiver) ? false : MR::isMsgStarPieceReflect(msg);
}

bool PoltaBattleLv1::receiveMsgEnemyAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (!isEnableDamage()) {
        return false;
    }

    if (!isEnableSensor(pReceiver)) {
        return false;
    }

    if (MR::isMsgExplosionAttack(msg)) {
        if (PoltaFunction::isBodySensor(getHost(), pReceiver)) {
            addDamageBody();
            if (mPoltaHP <= 0) {
                setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvBreakBody));
            } else {
                setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvDamageBody));
            }
            return true;
        } else if (PoltaFunction::isCoreSensor(getHost(), pReceiver)) {
            setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvDamageCore));
            return true;
        }
    }
    return false;
}

bool PoltaBattleLv1::isEnableSensor(const HitSensor* pSensor) const {
    if (isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvStagger)) && !mStateStagger->isEnableSensor()) {
        return false;
    }

    if (PoltaFunction::isBodySensor(getHost(), pSensor)) {
        return mPoltaHP > 0;
    }

    if (PoltaFunction::isCoreSensor(getHost(), pSensor)) {
        return mPoltaHP <= 0;
    }

    if (PoltaFunction::isHeadSensor(getHost(), pSensor)) {
        return mPoltaHP <= 0;
    }
    return false;
}

void PoltaBattleLv1::exeWait() {
    updateWait();
    if (MR::isGreaterStep(this, ::sWaitTime)) {
        if (mGenerateRockTiming == ::sGenerateGroundRockTiming && PoltaFunction::getCountDeadGroundRock(getHost()) >= 4) {
            setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvGenerateGroundRock));
        } else {
            setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvGenerateRock));
        }
        mGenerateRockTiming = (mGenerateRockTiming + 4) % 3;
    }
}

void PoltaBattleLv1::exeGenerateGroundRock() {
    MR::updateActorStateAndNextNerve(this, mStateGroundRockAttack, GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait));
}

void PoltaBattleLv1::exeGenerateRock() {
    MR::updateActorStateAndNextNerve(this, mStateGenerateRock, GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait));
}

void PoltaBattleLv1::exeDamageBody() {
    if (updateDamageBody(mPoltaHP == 2)) {
        setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvWait));
    }
}

void PoltaBattleLv1::exeBreakBody() {
    if (MR::isFirstStep(this)) {
        getHost()->appearStarPiece(10);
    }
    if (updateBreakBody()) {
        setNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvStagger));
    }
}

void PoltaBattleLv1::exeStagger() {
    if (MR::isFirstStep(this)) {
        mStateStagger->setActionName("StaggerLv1");
        MR::setStageBGMState(::sBgmStateStagger, ::sBgmStateStaggerChangeFrames);
        MR::startSound(getHost(), "SE_BV_POLTA_RUN_AWAY");
    }

    MR::updateActorState(this, mStateStagger);
}

void PoltaBattleLv1::endStagger() {
    MR::setStageBGMState(::sBgmStateNormal, ::sBgmStateNormalChangeFrames);
}

void PoltaBattleLv1::exeDamageCore() {
    if (MR::isFirstStep(this)) {
        MR::startSystemSE("SE_SY_VS_BOSS_DAMAGE_3");
        MR::startSound(getHost(), "SE_BV_POLTA_CORE_DAMAGE");
        MR::startSound(getHost(), "SE_BM_POLTA_CORE_DAMAGE");
    }
    if (updateDamageCore()) {
        kill();
    }
}

bool PoltaBattleLv1::isEnableDamage() const {
    if (isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvBreakBody)) || isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvDamageCore))) {
        return false;
    }
    return true;
}

bool PoltaBattleLv1::isEnableScream() const {
    return isNerve(GET_NERVE(PoltaBattleLv1, PoltaBattleLv1NrvBreakBody));
}

void PoltaBattleLv1::addDamageBody() {
    if (mPoltaHP > 0) {
        mPoltaHP--;
        PoltaFunction::setBodyHP(getHost(), mPoltaHP);
    }
}
