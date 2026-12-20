#include "Game/Boss/BossKameckStateBattle.hpp"
#include "Game/Boss/BossKameck.hpp"
#include "Game/Boss/BossKameckBattlePattarn.hpp"
#include "Game/Boss/BossKameckMoveRail.hpp"
#include "Game/Enemy/KameckBeam.hpp"
#include "Game/Enemy/KameckBeamHolder.hpp"
#include "Game/LiveActor/ActiveActorList.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const f32 sTurnPlayerDegree = 6.0f;
    static const s32 sWaitTime = 60;
    // static const _32 sNextMoveDistance = _;
    // static const _32 sChangeTargetDistance = _;
    // static const _32 sMoveAccel = _;
    // static const _32 sMoveFreq = _;
    // static const _32 sBrakeFreq = _;
    static const s32 sMoveTime = 90;
    // static const _32 sChangeTargetTime = _;
    static const s32 sFinalMoveTime = 40;
    // static const _32 sFinalChangeTargetTime = _;
    // static const _32 sHideMoveAccel = _;
    // static const _32 sHideMoveAccelLast = _;
    // static const _32 sHideMoveFreq = _;
    static const s32 sAttackWaitTime = 60;
    static const s32 sAttackTime = 30;
    // static const _32 sFinalAttackWaitTime = _;
    // static const _32 sFinalAttackTime = _;
    // static const _32 sAttackWaitFreq = _;
    static const s32 sShootTiming = 23;
    // static const _32 sWandLength = _;
    static const f32 sBeamSpeed = 20.0f;
    static const s32 sRecoverMoveStartTime = 60;
    static const s32 sSwingSeTiming = 12;
};  // namespace

namespace NrvBossKameckStateBattle {
    NEW_NERVE(BossKameckStateBattleNrvWait, BossKameckStateBattle, Wait);
    NEW_NERVE(BossKameckStateBattleNrvMove, BossKameckStateBattle, Move);
    NEW_NERVE(BossKameckStateBattleNrvHideMoveStart, BossKameckStateBattle, HideMoveStart);
    NEW_NERVE(BossKameckStateBattleNrvHideMove, BossKameckStateBattle, HideMove);
    NEW_NERVE(BossKameckStateBattleNrvHideMoveEnd, BossKameckStateBattle, HideMoveEnd);
    NEW_NERVE(BossKameckStateBattleNrvSummonKameckWait, BossKameckStateBattle, SummonKameckWait);
    NEW_NERVE(BossKameckStateBattleNrvSummonKameck, BossKameckStateBattle, SummonKameck);
    NEW_NERVE(BossKameckStateBattleNrvAttackWait, BossKameckStateBattle, AttackWait);
    NEW_NERVE(BossKameckStateBattleNrvAttack, BossKameckStateBattle, Attack);
    NEW_NERVE(BossKameckStateBattleNrvDamage, BossKameckStateBattle, Damage);
    NEW_NERVE(BossKameckStateBattleNrvRecover, BossKameckStateBattle, Recover);
    NEW_NERVE(BossKameckStateBattleNrvGuard, BossKameckStateBattle, Guard);
};  // namespace NrvBossKameckStateBattle

BossKameckStateBattle::BossKameckStateBattle(BossKameck* pBoss)
    : ActorStateBase< BossKameck >("ボスカメック戦闘状態", pBoss), mMoveRail(), mBattlePattarn(), mBeam(), mBeamEventListener(),
      _20(0.0f, 0.0f, 0.0f), _2C(-1), _30(1), _34(), _38(), mIsFinal(), mIsVs2() {
}

void BossKameckStateBattle::init() {
    initNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvWait));
}

void BossKameckStateBattle::appear() {
    ActorStateBaseInterface::appear();

    startMove();
    MR::onCalcGravity(getHost());
}

void BossKameckStateBattle::setMoveRail(BossKameckMoveRail* pMoveRail) {
    mMoveRail = pMoveRail;
}

void BossKameckStateBattle::setBattlePattarn(BossKameckBattlePattarn* pBattlePattarn) {
    mBattlePattarn = pBattlePattarn;
}

void BossKameckStateBattle::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (isEnableGuard() && MR::isSensorPlayer(pReceiver)) {
        if (isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvGuard))) {
            if (MR::sendMsgEnemyAttackFlipRot(pReceiver, pSender)) {
                return;
            }
        } else if (MR::isSensorEnemyAttack(pSender)) {
            if (!MR::sendMsgEnemyAttack(pReceiver, pSender)) {
                MR::sendMsgPush(pReceiver, pSender);
            }
        }
    }
}

bool BossKameckStateBattle::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgStarPieceReflect(msg)) {
        return true;
    }

    if (MR::isMsgJetTurtleAttack(msg)) {
        return requestDamage(pSender, pReceiver);
    }

    if (MR::isMsgPlayerSpinAttack(msg)) {
        return requestGuard(pSender, pReceiver);
    }

    return false;
}

bool BossKameckStateBattle::requestDamage(HitSensor* pSender, HitSensor* pReceiver) {
    if (isEnableDamage()) {
        if (mBeam != nullptr) {
            mBeam->kill();
            mBeam = nullptr;
        }

        getHost()->killAllBeam();
        MR::emitEffectHitBetweenSensors(getHost(), pSender, pReceiver, 0.0f, "HitMarkNormal");
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvDamage));

        return true;
    }

    return false;
}

bool BossKameckStateBattle::requestGuard(HitSensor* pSender, HitSensor* pReceiver) {
    if (isEnableGuard()) {
        if (mBeam != nullptr) {
            mBeam->kill();
            mBeam = nullptr;
        }

        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvGuard));

        return true;
    }

    return false;
}

void BossKameckStateBattle::control() {
    getHost()->updatePose();
}

bool BossKameckStateBattle::tryAttackWait() {
    if (MR::isGreaterStep(this, 120) && MR::isNear(getHost(), _20, 100.0f)) {
        if (tryChargeBram()) {
            setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttackWait));
        } else {
            startMove();
        }

        return true;
    }

    return false;
}

bool BossKameckStateBattle::trySummonKameck() {
    if (mBattlePattarn->_10 == nullptr) {
        return false;
    }

    if (_38 <= 3) {
        return false;
    }

    if (getHost()->getLivingKameckNum() == 0) {
        _38 = 0;
        return true;
    }

    return false;
}

bool BossKameckStateBattle::tryChargeBram() {
    if (getHost()->mActorList->isFull()) {
        return false;
    }

    mBeam = MR::startFollowKameckBeam(mBattlePattarn->goNextPattarn(), MR::getJointMtx(getHost(), "PowerStarC"), 1.0f, TVec3f(0.0f, 0.0f, 0.0f), mBeamEventListener);

    if (mBeam != nullptr) {
        mBeam->setEventListener(getHost()->mBeamEventListener);

        if (getHost()->getLivingKameckNum() == 0) {
            _38++;
        } else {
            _38 = 0;
        }

        return true;
    }

    return false;
}

void BossKameckStateBattle::startMove() {
    if (mIsVs2) {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveStart));
    } else {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvMove));
    }
}

void BossKameckStateBattle::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Wait");
    }

    MR::attenuateVelocity(getHost(), 0.96f);

    if (MR::isGreaterStep(this, ::sWaitTime)) {
        startMove();
    }
}

void BossKameckStateBattle::exeMove() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Wait");
        selectPosition();
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_FLOAT", getHost()->mVelocity.length() * 100.0f);

    s32 step = mIsFinal ? ::sFinalMoveTime : ::sMoveTime;

    if (MR::isLessEqualStep(this, step)) {
        if (MR::isNear(getHost(), _20, 100.0f) || MR::isNearPlayer(_20, 400.0f)) {
            selectPosition();
        }

        BossKameck* boss = getHost();
        MR::addVelocityAwayFromTarget(boss, *MR::getPlayerPos(), 1.5f, 0.0f, 0.0f, 500.0f);
    }

    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);
    MR::addVelocityMoveToTarget(getHost(), _20, 0.1f * 0.9f, 0.9f, 0.0f, 400.0f);
    MR::addVelocityKeepHeight(getHost(), _20, 0.0f, 0.5f, 50.0f);
    MR::attenuateVelocity(getHost(), 0.96f);

    if (tryAttackWait()) {
        return;
    }
}

void BossKameckStateBattle::exeHideMoveStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Hide");
        MR::startSound(getHost(), "SE_BM_KAMECK_HIDE_SPIN");
    }

    MR::zeroVelocity(getHost());
    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);

    if (MR::isActionEnd(getHost())) {
        MR::startSound(getHost(), "SE_BM_KAMECK_HIDE_SMOKE");
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMove));
    }
}

void BossKameckStateBattle::exeHideMove() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Move");
        MR::hideModelAndOnCalcAnim(getHost());
        selectPosition();
        _34 = 0;
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_HIDE_MOVE");

    f32 v2;

    if (mIsFinal) {
        v2 = 20.0f;
    } else {
        v2 = 15.0f;
    }

    MR::addVelocityMoveToTarget(getHost(), _20, v2 * 0.1f, v2, 0.0f, 400.0f);
    MR::addVelocityKeepHeight(getHost(), _20, 0.0f, 0.5f, 50.0f);
    MR::attenuateVelocity(getHost(), 0.9f);
    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);

    if (MR::isNear(getHost(), _20, 100.0f)) {
        if (_30 <= _34) {
            setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveEnd));
        } else {
            _34++;

            if (_30 == _34) {
                selectStoppablePosition();
            } else {
                selectPosition();
            }
        }
    }
}

void BossKameckStateBattle::exeHideMoveEnd() {
    if (MR::isFirstStep(this)) {
        MR::showModel(getHost());
        MR::startAction(getHost(), "Appear");
        MR::startSound(getHost(), "SE_BM_KAMECK_APPEAR_SMOKE");
        MR::startSound(getHost(), "SE_BM_KAMECK_APPEAR_SPIN");
    }

    MR::zeroVelocity(getHost());
    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);

    if (MR::isActionEnd(getHost())) {
        if (trySummonKameck()) {
            setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameckWait));
        } else if (tryChargeBram()) {
            setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttackWait));
        } else {
            startMove();
        }
    }
}

void BossKameckStateBattle::exeSummonKameckWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "SummonWait");
    }

    MR::zeroVelocity(getHost());
    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameck));
    }
}

void BossKameckStateBattle::exeSummonKameck() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Summon");
        getHost()->appearKameck();
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvWait));
    }
}

void BossKameckStateBattle::exeAttackWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "AttackWait");
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_STAFF_TURN");
    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);
    MR::addVelocityMoveToTarget(getHost(), _20, 0.1f * 0.9f, 0.9f, 0.0f, 400.0f);
    MR::addVelocityKeepHeight(getHost(), _20, 0.0f, 0.2f, 50.0f);
    MR::attenuateVelocity(getHost(), 0.9f);

    if (MR::isGreaterStep(this, ::sAttackWaitTime)) {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttack));
    }
}

void BossKameckStateBattle::exeAttack() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Attack");
    }

    if (MR::isStep(this, ::sSwingSeTiming)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_STAFF_SWING");
        MR::startSound(getHost(), "SE_BV_KAMECK_STAFF_SWING");
    }

    if (MR::isStep(this, ::sShootTiming)) {
        mBeam->requestShootToPlayerGround(::sBeamSpeed);
        getHost()->mActorList->addActor(mBeam);
        mBeam = nullptr;
        MR::startSound(getHost(), "SE_BM_KAMECK_STAFF_EFFECT");
    }

    MR::attenuateVelocity(getHost(), 0.96f);

    if (MR::isGreaterStep(this, ::sAttackTime)) {
        setNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvWait));
    }
}

void BossKameckStateBattle::exeDamage() {
    if (MR::isFirstStep(this)) {
        MR::zeroVelocity(getHost());

        if (mIsFinal) {
            MR::stopStageBGM(30);
            MR::startAction(getHost(), "Down");
            MR::startSound(getHost(), "SE_BV_KAMECK_LAST_DAMAGE");
            MR::startSound(getHost(), "SE_BM_KAMECK_LAST_DAMAGE");
        } else {
            MR::startAction(getHost(), "Damage");
            MR::startSound(getHost(), "SE_BV_KAMECK_DAMAGE");
            MR::startSound(getHost(), "SE_BM_KAMECK_DAMAGE");
        }
    }

    if (MR::isActionEnd(getHost())) {
        kill();
    }
}

void BossKameckStateBattle::exeRecover() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Recover");
        MR::startSound(getHost(), "SE_BM_KAMECK_RECOVER");
    }

    if (MR::isGreaterStep(this, ::sRecoverMoveStartTime)) {
        MR::turnDirectionToPlayerDegree(getHost(), &getHost()->_A0, ::sTurnPlayerDegree);
        MR::addVelocityMoveToTarget(getHost(), _20, 0.1f * 0.9f, 0.9f, 0.0f, 400.0f);
        MR::addVelocityKeepHeight(getHost(), _20, 0.0f, 0.5f, 50.0f);
        MR::attenuateVelocity(getHost(), 0.96f);
    }

    if (MR::isGreaterStep(this, ::sRecoverMoveStartTime)) {
        if (MR::isNear(getHost(), _20, 100.0f)) {
            MR::validateHitSensors(getHost());
            startMove();
        }
    }
}

void BossKameckStateBattle::exeGuard() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Guard");
        MR::turnDirectionToTarget(getHost(), &getHost()->_A0, *MR::getPlayerPos(), 0.3f);
    }

    MR::attenuateVelocity(getHost(), 0.96f);

    if (MR::isActionEnd(getHost())) {
        startMove();
    }
}

void BossKameckStateBattle::selectStoppablePosition() {
    _2C = mMoveRail->calcRandomStoppableIndex(_2C);
    mMoveRail->calcMovePosition(&_20, _2C);
}

void BossKameckStateBattle::selectPosition() {
    _2C = mMoveRail->calcRandomIndex(_2C);
    mMoveRail->calcMovePosition(&_20, _2C);
}

bool BossKameckStateBattle::isEnableDamage() const {
    if (isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvMove)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveStart)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveEnd)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameckWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameck)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttackWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttack))) {
        return true;
    }

    return false;
}

bool BossKameckStateBattle::isEnableGuard() const {
    if (isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvMove)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveStart)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvHideMoveEnd)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameckWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvSummonKameck)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttackWait)) ||
        isNerve(GET_NERVE(BossKameckStateBattle, BossKameckStateBattleNrvAttack))) {
        return true;
    }

    return false;
}
