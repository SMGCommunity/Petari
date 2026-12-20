#include "Game/NPC/RabbitStateWaitStart.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/StarPointerUtil.hpp"
#include "Game/Util/TalkUtil.hpp"

namespace {
    static const f32 sGravityAccel = 0.1f;
    static const s32 sSmallTurnTime = 30;
    static const s32 sSmallTurnStopTime = 30;
    static const f32 sSmallTurnDegree = 6.0f;
    static const f32 sSmallTurnStartDegree = 45.0f;
    static const f32 sSpinDegree = 2.0f;
    static const f32 sInStartTalkRange = 300.0f;
};  // namespace

namespace NrvRabbitStateWaitStart {
    NEW_NERVE(RabbitStateWaitStartNrvWait, RabbitStateWaitStart, Wait);
    NEW_NERVE(RabbitStateWaitStartNrvSmallTurn, RabbitStateWaitStart, SmallTurn);
    NEW_NERVE(RabbitStateWaitStartNrvHitReaction, RabbitStateWaitStart, HitReaction);
    NEW_NERVE(RabbitStateWaitStartNrvTrample, RabbitStateWaitStart, Trample);
    NEW_NERVE(RabbitStateWaitStartNrvSpin, RabbitStateWaitStart, Spin);
    NEW_NERVE(RabbitStateWaitStartNrvPointing, RabbitStateWaitStart, Pointing);
    NEW_NERVE(RabbitStateWaitStartNrvTalk, RabbitStateWaitStart, Talk);
};  // namespace NrvRabbitStateWaitStart

RabbitStateWaitStart::RabbitStateWaitStart(LiveActor* pHost, TVec3f* mHostFrontVec, TalkMessageCtrl* pTalkCtrl)
    : ActorStateBase("うさぎ会話待ち状態", pHost), mTalkActionName("Wait"), mHostFrontVec(mHostFrontVec), mTalkCtrl(pTalkCtrl), _1C(), _1D(true) {
}

void RabbitStateWaitStart::setTalkActionName(const char* pName) {
    mTalkActionName = pName;
}

void RabbitStateWaitStart::init() {
    initNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
}

void RabbitStateWaitStart::appear() {
    ActorStateBaseInterface::appear();

    setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
}

void RabbitStateWaitStart::control() {
    tryPointing();
}

bool RabbitStateWaitStart::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgStarPieceAttack(msg) || MR::isMsgPlayerHitAll(msg)) {
        return requestHitReaction();
    }

    if (MR::isMsgPlayerHipDrop(msg)) {
        MR::sendMsgAwayJump(pSender, pReceiver);

        return requestTrample();
    }

    if (MR::isMsgPlayerTrample(msg)) {
        return requestTrample();
    }

    return false;
}

bool RabbitStateWaitStart::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgSpinStormRange(msg)) {
        return requestSpin();
    }

    return false;
}

bool RabbitStateWaitStart::requestTrample() {
    if (isEnableReaction()) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvTrample));

        return true;
    }

    return false;
}

bool RabbitStateWaitStart::requestSpin() {
    if (isEnableReaction()) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvSpin));

        return true;
    }

    return false;
}

bool RabbitStateWaitStart::requestHitReaction() {
    if (isEnableReaction()) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvHitReaction));

        return true;
    }

    return false;
}

bool RabbitStateWaitStart::isEnableReaction() const {
    if (isNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait)) ||
        isNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvSmallTurn)) ||
        isNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvTrample)) ||
        isNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvTalk)) && MR::isShortTalk(mTalkCtrl)) {
        return true;
    }

    return false;
}

bool RabbitStateWaitStart::trySmallTurn() {
    if (MR::isGreaterStep(this, ::sSmallTurnTime) && !MR::isFaceToPlayerHorizontalDegree(getHost(), *mHostFrontVec, ::sSmallTurnStartDegree)) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvSmallTurn));

        return true;
    }

    return false;
}

bool RabbitStateWaitStart::tryTalk() {
    if (MR::isNearPlayer(getHost(), ::sInStartTalkRange) && MR::tryTalkNearPlayer(mTalkCtrl)) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvTalk));

        return true;
    }

    return false;
}

bool RabbitStateWaitStart::tryPointing() {
    if (!MR::isExistStarPointerTarget(getHost())) {
        return false;
    }

    if (!isEnableReaction()) {
        return false;
    }

    if (MR::isStarPointerPointing2POnPressButton(getHost(), "弱", true, false)) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvPointing));

        return true;
    }

    return false;
}

void RabbitStateWaitStart::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Wait");
        MR::validateClipping(getHost());
        MR::zeroVelocity(getHost());
    }

    if (_1D) {
        if (MR::isExistBinder(getHost()) && !MR::isBindedGround(getHost())) {
            MR::addVelocityToGravity(getHost(), ::sGravityAccel);
        } else {
            MR::zeroVelocity(getHost());
        }
    }

    if (tryTalk()) {
        return;
    }

    if (trySmallTurn()) {
        return;
    }
}

void RabbitStateWaitStart::exeSmallTurn() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "TurnSmall");
    }

    MR::turnDirectionToPlayerDegree(getHost(), mHostFrontVec, ::sSmallTurnDegree);
    MR::zeroVelocity(getHost());

    if (!tryTalk() && MR::isGreaterStep(this, ::sSmallTurnStopTime)) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
    }
}

void RabbitStateWaitStart::exeHitReaction() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Reaction");
        MR::limitedStarPieceHitSound();
        MR::startSound(getHost(), "SE_SM_RABBIT_STAR_PIECE_HIT");
        MR::startSound(getHost(), "SE_SV_RABBIT_STAR_PIECE_HIT");
    }

    MR::zeroVelocity(getHost());

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
    }
}

void RabbitStateWaitStart::exeTrample() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Press");
        MR::startSound(getHost(), "SE_SM_NPC_TRAMPLED");
        MR::startSound(getHost(), "SE_SV_RABBIT_TRAMPLED");
    }

    MR::zeroVelocity(getHost());

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
    }
}

void RabbitStateWaitStart::exeSpin() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Spin");
        MR::startSound(getHost(), "SE_SV_RABBIT_SPIN");
        MR::startSound(getHost(), "SE_SM_RABBIT_SPIN");
    }

    MR::turnDirectionToPlayerDegree(getHost(), mHostFrontVec, ::sSpinDegree);
    MR::zeroVelocity(getHost());

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
    }
}

void RabbitStateWaitStart::exePointing() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Pointing");
        MR::startDPDHitSound();
    }

    MR::startLevelSound(getHost(), "SE_SM_LV_RABBIT_POINT");
    MR::zeroVelocity(getHost());

    if ((MR::isShortTalk(mTalkCtrl) || !tryTalk()) && MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
    }
}

void RabbitStateWaitStart::exeTalk() {
    if (MR::isFirstStep(this)) {
        MR::invalidateClipping(getHost());
        MR::startAction(getHost(), mTalkActionName);
        MR::zeroVelocity(getHost());
    }

    MR::turnDirectionToPlayerDegreeHorizon(getHost(), mHostFrontVec, 30.0f);

    if (MR::tryTalkNearPlayerAtEnd(mTalkCtrl)) {
        if (_1C) {
            kill();
        } else {
            setNerve(GET_NERVE(RabbitStateWaitStart, RabbitStateWaitStartNrvWait));
        }
    }
}
