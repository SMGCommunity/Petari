#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/Boss/KoopaStateDamageEscape.hpp"
#include "Game/Boss/KoopaStateGuard.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"

namespace {
    static MR::ActorMoveParam sFindParam = {0.0f, 1.0f, 0.98f, 3.0f};
    static const f32 sChasePlayerJumpSpeed = 15.0f;
    static const f32 sWalkAnimRate = 0.18f;
    static const s32 sWanderStepToAttackMin = 60;
    static const s32 sWanderStepToAttackMax = 120;
    static const s32 sSearchStep = 120;
    static const f32 sSearchTurnSpeed = 2.4f;
    static const f32 sFindJumpSpeed = 10.0f;
};  // namespace

KoopaBattleBase::KoopaBattleBase(const char* pName, Koopa* pKoopa)
    : ActorStateBase< Koopa >(pName, pKoopa), mStateDamageEscape(), mStateGuard(), mWanderTime(-1) {
}

void KoopaBattleBase::init() {
    mStateDamageEscape = new KoopaStateDamageEscape(getHost());
    mStateGuard = new KoopaStateGuard(getHost());
}

void KoopaBattleBase::kill() {
    ActorStateBaseInterface::kill();

    MR::zeroVelocity(getHost());

    KoopaFunction::startRecoverKoopaArmor(getHost());
    KoopaFunction::startRecoverKoopaTailThorn(getHost());

    MR::overlayWithPreviousScreen(2);
}

void KoopaBattleBase::updateChasePlayer(const MR::ActorMoveParam& rMoveParam) {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Walk");
        MR::onBind(getHost());
        KoopaFunction::startFaceCtrl(getHost());
    }

    if (MR::isBindedWall(getHost())) {
        if (!MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body"))) {
            MR::addVelocityJump(getHost(), ::sChasePlayerJumpSpeed);
        }
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, rMoveParam);

    MR::setBckRate(getHost(), MR::calcVelocityLength(getHost()) * ::sWalkAnimRate);
}

bool KoopaBattleBase::updateWander(const MR::ActorMoveParam& rMoveParam) {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Walk");

        MR::onBind(getHost());

        KoopaFunction::endFaceCtrl(getHost(), -1);

        mWanderTime = MR::getRandom(::sWanderStepToAttackMin, ::sWanderStepToAttackMax);
    }

    if (MR::isBindedWall(getHost())) {
        if (!MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body"))) {
            MR::addVelocityJump(getHost(), ::sChasePlayerJumpSpeed);
        }
    }

    MR::moveAndTurnToDirection(getHost(), KoopaFunction::getKoopaFrontPtr(getHost()), KoopaFunction::getKoopaFront(getHost()), rMoveParam);

    MR::setBckRate(getHost(), MR::calcVelocityLength(getHost()) * ::sWalkAnimRate);

    return MR::isStep(this, mWanderTime);
}

bool KoopaBattleBase::updateSearch() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Search");
        MR::zeroVelocity(getHost());
    }

    MR::rotateVecDegree(KoopaFunction::getKoopaFrontPtr(getHost()), getHost()->mGravity, ::sSearchTurnSpeed);

    if (MR::isStep(this, ::sSearchStep)) {
        return true;
    }

    return false;
}

bool KoopaBattleBase::updateFind() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Find");
        MR::setVelocityJump(getHost(), ::sFindJumpSpeed);
    }

    MR::moveAndTurnToPlayer(getHost(), KoopaFunction::getKoopaFrontPtr(getHost()), ::sFindParam);

    if (!MR::isFirstStep(this) && MR::isBindedGround(getHost())) {
        MR::tryRumblePadAndCameraDistanceMiddle(getHost(), 800.0f, 1200.0f, 2000.0f);
        return true;
    }

    return false;
}

bool KoopaBattleBase::updateRecover(const Nerve* pNerve) {
    if (MR::isFirstStep(this)) {
        MR::zeroVelocity(getHost());
        MR::startAction(getHost(), "Recover");
        KoopaFunction::startRecoverKoopaArmor(getHost());
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(pNerve);

        return true;
    }

    return false;
}

KoopaBattleBase::~KoopaBattleBase() {
}

void MR::moveAndTurnToPlayer(LiveActor* pActor, TVec3f* pVec, const MR::ActorMoveParam& rMoveParam) {
    moveAndTurnToPlayer(pActor, pVec, rMoveParam._0, rMoveParam._4, rMoveParam._8, rMoveParam._C);
}
