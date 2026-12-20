#include "Game/Boss/KoopaStateChaseRoll.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFigureBall.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/Boss/KoopaRockBreak.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sStartParam = {0.0f, 0.5f, 1.0f, 3.0f};
    static MR::ActorMoveParam sChaseRollParam = {1.1f, 2.0f, 0.95f, 1.5f};
    static MR::ActorMoveParam sChaseRollParamFast = {1.5f, 2.0f, 0.95f, 1.5f};
    static MR::ActorMoveParam sEndParam = {0.0f, 1.0f, 0.98f, 1.0f};
    static const s32 sWaitToStartStep = 60;
    static const s32 sWaitToStartStepAngry = 60;
    static const s32 sStartStepToJump = 24;
    static const f32 sStartJumpSpeed = 30.0f;
    static const f32 sRotateSpeed = 5.0f;
    static const s32 sStepRollGround = 900;
    static const f32 sEndJumpSpeed = 30.0f;
};  // namespace

namespace NrvKoopaStateChaseRoll {
    NEW_NERVE(KoopaStateChaseRollNrvWaitToStart, KoopaStateChaseRoll, WaitToStart);
    NEW_NERVE(KoopaStateChaseRollNrvStart, KoopaStateChaseRoll, Start);
    NEW_NERVE(KoopaStateChaseRollNrvRollAir, KoopaStateChaseRoll, RollAir);
    NEW_NERVE(KoopaStateChaseRollNrvRollGround, KoopaStateChaseRoll, RollGround);
    NEW_NERVE(KoopaStateChaseRollNrvEndAir, KoopaStateChaseRoll, EndAir);
    NEW_NERVE(KoopaStateChaseRollNrvEndLand, KoopaStateChaseRoll, EndLand);
};  // namespace NrvKoopaStateChaseRoll

KoopaStateChaseRoll::KoopaStateChaseRoll(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[転がり追跡攻撃]", pKoopa), mFigureBall(), mRollDelay(::sWaitToStartStep) {
}

void KoopaStateChaseRoll::init() {
    initNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvStart));

    KoopaFunction::initKoopaCamera(getHost(), "ロール追跡開始");

    KoopaFunction::createKoopaRock(getHost());

    mFigureBall = new KoopaFigureBall("追跡ボール", getHost(), 260.0f, &::sChaseRollParam);
    mFigureBall->initWithoutIter();

    kill();
}

void KoopaStateChaseRoll::appear() {
    MR::zeroVelocity(getHost());

    ActorStateBaseInterface::appear();

    MR::validateHitSensor(getHost(), "ChaseRollFace");
    MR::validateHitSensor(getHost(), "ChaseRollAttack");
    MR::validateHitSensor(getHost(), "ChaseRollStarPiece");

    if (KoopaFunction::isKoopaAngry(getHost())) {
        mFigureBall->mMoveParam = &::sChaseRollParamFast;
        mRollDelay = ::sWaitToStartStepAngry;
    } else {
        mFigureBall->mMoveParam = &::sChaseRollParam;
        mRollDelay = ::sWaitToStartStep;
    }

    if (mRollDelay >= 0) {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvWaitToStart));
    } else {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvStart));
    }
}

void KoopaStateChaseRoll::kill() {
    ActorStateBaseInterface::kill();

    MR::invalidateHitSensor(getHost(), "ChaseRollFace");
    MR::invalidateHitSensor(getHost(), "ChaseRollAttack");
    MR::invalidateHitSensor(getHost(), "ChaseRollStarPiece");

    MR::tryDeleteEffect(KoopaFunction::getKoopaRock(getHost()), "RollingSmoke");
    KoopaFunction::getKoopaRock(getHost())->kill();

    KoopaFunction::endKoopaCamera(getHost(), "ロール追跡開始", false);

    KoopaFunction::startFaceCtrl(getHost());
}

bool KoopaStateChaseRoll::tryCalcAndSetBaseMtx() {
    if (isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvRollAir)) ||
        isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvRollGround))) {
        MR::setBaseTRMtx(getHost(), mFigureBall->getBaseMtx());

        return true;
    }

    return false;
}

bool KoopaStateChaseRoll::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isSensorPlayer(pReceiver) && MR::isSensor(pSender, "ChaseRollAttack") && MR::sendMsgEnemyAttackMaximum(pReceiver, pSender)) {
        return true;
    }

    if (MR::isSensor(pSender, "ChaseRollAttack") && KoopaFunction::tryKoopaAttackMapObj(pSender, pReceiver)) {
        return true;
    }

    return false;
}

bool KoopaStateChaseRoll::tryDamage(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (!MR::isMsgPlayerSpinAttack(msg) || !MR::isSensor(pReceiver, "ChaseRollFace")) {
        return false;
    }

    if (isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvRollGround))) {
        KoopaRockBreak* pKoopaRockBreak = KoopaFunction::getKoopaRockBreak(getHost());
        pKoopaRockBreak->mIsCalcOwnMtx = true;
        KoopaFunction::getKoopaRockBreak(getHost())->appear();
        MR::calcAnimDirect(KoopaFunction::getKoopaRockBreak(getHost()));

        MR::startAction(KoopaFunction::getKoopaRockBreak(getHost()), "Break");
        MR::startSound(getHost(), "SE_BM_KOOPA_ROCK_BREAK");

        pKoopaRockBreak = KoopaFunction::getKoopaRockBreak(getHost());
        pKoopaRockBreak->mIsCalcOwnMtx = false;

        return true;
    }

    return false;
}

bool KoopaStateChaseRoll::isEnableGuard() const {
    if (isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvWaitToStart)) ||
        isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndAir)) ||
        isNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndLand))) {
        return true;
    }

    return false;
}

void KoopaStateChaseRoll::exeWaitToStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Wait");
    }

    if (MR::isStep(this, mRollDelay)) {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvStart));
    }
}

void KoopaStateChaseRoll::exeStart() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::getKoopaRock(getHost())->appear();
        KoopaFunction::getKoopaRockBreak(getHost())->appear();

        KoopaRockBreak* pKoopaRockBreak = KoopaFunction::getKoopaRockBreak(getHost());
        pKoopaRockBreak->mIsCalcOwnMtx = true;

        MR::startAction(getHost(), "ChaseRollStart");
        MR::startAction(KoopaFunction::getKoopaRock(getHost()), "AttackRollStart");
        MR::startAction(KoopaFunction::getKoopaRockBreak(getHost()), "AttackRollStart");

        KoopaFunction::startKoopaCamera(getHost(), "ロール追跡開始");
        KoopaFunction::endFaceCtrl(getHost(), -1);
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_ROCK_GATHER");

    if (MR::isStep(this, ::sStartStepToJump)) {
        MR::setVelocityJump(getHost(), ::sStartJumpSpeed);
    }

    if (MR::isGreaterStep(this, ::sStartStepToJump)) {
        MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sStartParam);
    }

    if (MR::isActionEnd(getHost())) {
        mFigureBall->appear();
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvRollAir));
    } else if (MR::isPlayerDamaging()) {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndAir));
    }
}

void KoopaStateChaseRoll::exeRollAir() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "ChaseRoll");
        MR::startAction(KoopaFunction::getKoopaRock(getHost()), "AttackRoll");
    }

    mFigureBall->mAngle += ::sRotateSpeed;
    mFigureBall->movement();

    getHost()->mPosition.set(mFigureBall->mPosition);

    if (MR::isBindedGround(mFigureBall)) {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvRollGround));
    } else if (MR::isPlayerDamaging()) {
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndAir));
    }
}

void KoopaStateChaseRoll::exeRollGround() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::endKoopaCamera(getHost(), "ロール追跡開始", false);
        MR::emitEffect(KoopaFunction::getKoopaRock(getHost()), "RollingSmoke");
    }

    mFigureBall->movement();

    getHost()->mPosition.set(mFigureBall->mPosition);

    MR::sendMsgEnemyAttackToBindedSensor(mFigureBall, getHost()->getSensor("ChaseRollFace"));

    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_CHACE_ROLL");

    if (MR::isPlayerDamaging() || MR::isGreaterStep(this, ::sStepRollGround)) {
        MR::deleteEffect(KoopaFunction::getKoopaRock(getHost()), "RollingSmoke");

        mFigureBall->kill();

        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndAir));
    }
}

void KoopaStateChaseRoll::exeEndAir() {
    if (MR::isFirstStep(this)) {
        MR::setVelocityJump(getHost(), ::sEndJumpSpeed);

        MR::startAction(getHost(), "ChaseRollEnd");
        MR::startAction(KoopaFunction::getKoopaRock(getHost()), "AttackRollEnd");

        KoopaRockBreak* pKoopaRockBreak = KoopaFunction::getKoopaRockBreak(getHost());
        pKoopaRockBreak->mIsCalcOwnMtx = true;

        KoopaFunction::getKoopaRockBreak(getHost())->appear();
        MR::calcAnimDirect(KoopaFunction::getKoopaRockBreak(getHost()));
        MR::startAction(KoopaFunction::getKoopaRockBreak(getHost()), "AttackRollEnd");

        pKoopaRockBreak = KoopaFunction::getKoopaRockBreak(getHost());
        pKoopaRockBreak->mIsCalcOwnMtx = false;

        MR::startSound(getHost(), "SE_BM_KOOPA_ROCK_BREAK");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sEndParam);

    if (!MR::isFirstStep(this) && MR::isBindedGround(getHost())) {
        MR::zeroVelocity(getHost());
        setNerve(GET_NERVE(KoopaStateChaseRoll, KoopaStateChaseRollNrvEndLand));
    }
}

void KoopaStateChaseRoll::exeEndLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "ChaseRollLand");
    }

    if (MR::isBckStopped(getHost())) {
        kill();
    }
}

KoopaStateChaseRoll::~KoopaStateChaseRoll() {
}
