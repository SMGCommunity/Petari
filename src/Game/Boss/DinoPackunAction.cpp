#include "Game/Boss/DinoPackunAction.hpp"
#include "Game/Boss/DinoPackun.hpp"
#include "Game/LiveActor/EffectKeeper.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/Util.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include <JSystem/JGeometry/TVec.hpp>

DinoPackunAction::DinoPackunAction(const char* pName, DinoPackun* pParent) : ActorStateBase< DinoPackun >(pName, pParent) {
    _10 = 1.0f;
}

bool DinoPackunAction::sendBlowAttackMessage(HitSensor* pSender, HitSensor* pReceiver, bool a3) {
    TVec3f direction;
    MR::calcSensorDirection(&direction, pSender, pReceiver);

    if (getHost()->mVelocity.dot(direction) >= 0.0f) {
        if (a3) {
            if (MR::sendMsgEnemyAttackFireStrong(pReceiver, pSender)) {
                return true;
            }
        } else if (MR::sendMsgEnemyAttackMaximum(pReceiver, pSender)) {
            return true;
        }
    } else if (a3) {
        if (MR::sendMsgEnemyAttackFire(pReceiver, pSender)) {
            return true;
        }
    } else if (MR::sendMsgEnemyAttackStrong(pReceiver, pSender)) {
        return true;
    }

    return false;
}

bool DinoPackunAction::sendHitAttackMessage(HitSensor* pSender, HitSensor* pReceiver, bool a3) {
    if (a3) {
        if (MR::sendMsgEnemyAttackFire(pReceiver, pSender)) {
            return true;
        }
    } else if (MR::sendMsgEnemyAttackStrong(pReceiver, pSender)) {
        return true;
    }

    return false;
}

bool DinoPackunAction::updateTurn(s32 turnTime, f32 turnSpeed) {
    TVec3f side;
    MR::calcSideVec(&side, getHost());
    TVec3f direction(side * _10);
    MR::turnDirectionDegree(getHost(), &getHost()->_E8, direction, turnSpeed);
    getHost()->updateNormalVelocity();
    return MR::isGreaterStep(this, turnTime);
}

bool DinoPackunAction::updateWalk(s32 a1, f32 a2, s32 a3) {
    MR::addVelocityMoveToDirection(getHost(), getHost()->_E8, a2);

    if (a2 > 1.2f) {
        getHost()->updateRunVelocity();
    } else {
        getHost()->updateNormalVelocity();
    }

    getHost()->updateFootPrintNerve(getNerveStep(), a3);
    if (MR::isGreaterStep(this, a1)) {
        selectTurnDirection();
        return true;
    }

    return false;
}

bool DinoPackunAction::updateChase(s32 a1, f32 a2, f32 a3, f32 a4, s32 a5, s32 a6) {
    if (MR::isFaceToPlayerDegree(getHost(), getHost()->_E8, a2)) {
        MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_E8, a3);
    }

    getHost()->updateFootPrintNerve(getNerveStep(), a6);
    MR::addVelocityMoveToDirection(getHost(), getHost()->_E8, (a4 * MR::calcNerveRate(this, a5)));
    getHost()->updateRunVelocity();
    if (MR::isGreaterStep(this, a1)) {
        return true;
    }

    return false;
}

void DinoPackunAction::selectTurnDirection() {
    if (MR::isHalfProbability()) {
        _10 = 1.0f;
    } else {
        _10 = -1.0f;
    }
}

DinoPackunAction::~DinoPackunAction() {
}

bool DinoPackunAction::updateStart() {
    getHost()->updateNormalVelocity();

    if (MR::isBckOneTimeAndStopped(getHost())) {
        MR::startBck(getHost(), "Wait");
    }

    if (MR::isGreaterStep(this, 60)) {
        return true;
    }

    return false;
}

bool DinoPackunAction::updateFind(s32 a1, f32 a2) {
    if (MR::isFirstStep(this)) {
        MR::startBck(getHost(), "Find");
        MR::startSound(getHost(), "SE_BV_D_PAKKUN_FIND");
        MR::startSound(getHost(), "SE_BM_D_PAKKUN_SLAVER");
    }

    if (MR::isStep(this, a1)) {
        MR::startSound(getHost(), "SE_BM_D_PAKKUN_LAND");
    }

    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_E8, a2);
    getHost()->updateNormalVelocity();

    if (MR::isBckStopped(getHost())) {
        return true;
    }

    return false;
}

bool DinoPackunAction::updateCoolDown(s32 a1) {
    if (MR::isFirstStep(this)) {
        MR::startBck(getHost(), "CoolDown");
    }

    getHost()->updateNormalVelocity();

    if (MR::isGreaterStep(this, a1)) {
        return true;
    }

    return false;
}

bool DinoPackunAction::updateAttackHit() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "AttackHit");
        MR::startSound(getHost(), "SE_BV_D_PAKKUN_GLAD");
        MR::startSound(getHost(), "SE_BM_D_PAKKUN_SLAVER");
    }

    getHost()->updateNormalVelocity();

    if (MR::isActionEnd(getHost())) {
        return true;
    }

    return false;
}

bool DinoPackunAction::receiveOtherMsgTail(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

bool DinoPackunAction::receiveMsgPlayerAttackTail(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

void DinoPackunAction::attackSensorTail(HitSensor* pSender, HitSensor* pReceiver) {
}

bool DinoPackunAction::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

bool DinoPackunAction::receiveMsgPush(HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

bool DinoPackunAction::receiveMsgEnemyAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

bool DinoPackunAction::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    return false;
}

void DinoPackunAction::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
}
