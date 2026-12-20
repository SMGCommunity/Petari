#include "Game/Boss/KoopaStateAttackHipDrop.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sParamRunStart = {3.0f, 1.0f, 0.9f, 3.0f};
    static MR::ActorMoveParam sParamJumpStart = {0.0f, 1.0f, 0.95f, 0.0f};
    static MR::ActorMoveParam sFallParam = {0.0f, 1.0f, 1.0f, 0.0f};
    static const f32 sDistanceToJump = 1000.0f;
    static const f32 sDistanceToJumpVs3 = 2000.0f;
    static const s32 sRunStepMax = 180;
    static const f32 sRunWallJumpSpeed = 10.0f;
    static const f32 sJumpUpSpeedFrontMax = 20.0f;
    static const f32 sJumpUpSpeedUp = 50.0f;
    static const f32 sJumpUpGravity = 1.0f;
    static const f32 sJumpUpTurnSpeed = 3.0f;
    static const s32 sJumpWaitAirStep = 30;
    static const s32 sJumpWaitAirStepVs2 = 15;
    static const s32 sJumpWaitAirStepVs3 = 15;
    static const f32 sJumpWaitAirTurnSpeed = 2.0f;
    // static const f32 sJumpAttackDownSpeed = _;
    // static const f32 sJumpAttackGravity = _;
};  // namespace

namespace NrvKoopaStateAttackHipDrop {
    NEW_NERVE(KoopaStateAttackHipDropNrvRun, KoopaStateAttackHipDrop, Run);
    NEW_NERVE(KoopaStateAttackHipDropNrvJumpStart, KoopaStateAttackHipDrop, JumpStart);
    NEW_NERVE(KoopaStateAttackHipDropNrvJumpUp, KoopaStateAttackHipDrop, JumpUp);
    NEW_NERVE(KoopaStateAttackHipDropNrvJumpWaitAir, KoopaStateAttackHipDrop, JumpWaitAir);
    NEW_NERVE(KoopaStateAttackHipDropNrvJumpAttackDown, KoopaStateAttackHipDrop, JumpAttackDown);
    NEW_NERVE(KoopaStateAttackHipDropNrvLand, KoopaStateAttackHipDrop, Land);
    NEW_NERVE(KoopaStateAttackHipDropNrvDamage, KoopaStateAttackHipDrop, Damage);
};  // namespace NrvKoopaStateAttackHipDrop

KoopaStateAttackHipDrop::KoopaStateAttackHipDrop(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[ヒップドロップ攻撃]", pKoopa), mGroundPosition(0.0f, 0.0f, 0.0f), mMaxAttacks(1), mAttacks(), mAttackDelay(30), mJumpTime() {
}

void KoopaStateAttackHipDrop::init() {
    KoopaFunction::initKoopaCamera(getHost(), "ヒップドロップ攻撃");
    KoopaFunction::initKoopaCamera(getHost(), "ヒップドロップ着地");
    KoopaFunction::initKoopaCamera(getHost(), "ヒップドロップ着地（マリオ痺れ）");

    initNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvRun));

    kill();
}

void KoopaStateAttackHipDrop::appear() {
    MR::onCalcGravity(getHost());
    MR::onBind(getHost());

    ActorStateBaseInterface::appear();

    MR::validateHitSensor(getHost(), "AttackHipDrop");

    mAttacks = 0;

    if (KoopaFunction::isKoopaVs1(getHost())) {
        mMaxAttacks = 3;
        mAttackDelay = ::sJumpWaitAirStep;

        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvRun));
    } else if (KoopaFunction::isKoopaVs2(getHost())) {
        mMaxAttacks = 2;
        mAttackDelay = ::sJumpWaitAirStepVs2;

        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpUp));
    } else {
        mAttackDelay = ::sJumpWaitAirStepVs3;

        if (KoopaFunction::isKoopaAngry(getHost())) {
            mMaxAttacks = 2;
        } else {
            mMaxAttacks = 3;
        }

        if (MR::isNearPlayer(getHost(), ::sDistanceToJumpVs3)) {
            setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpUp));
        } else {
            setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvRun));
        }
    }
}

void KoopaStateAttackHipDrop::kill() {
    KoopaFunction::endKoopaCamera(getHost(), "ヒップドロップ攻撃", false);
    KoopaFunction::endKoopaCamera(getHost(), "ヒップドロップ着地", false);
    KoopaFunction::endKoopaCamera(getHost(), "ヒップドロップ着地（マリオ痺れ）", false);

    MR::invalidateHitSensor(getHost(), "AttackHipDrop");

    ActorStateBaseInterface::kill();
}

bool KoopaStateAttackHipDrop::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpAttackDown)) && MR::isSensor(pSender, "AttackHipDrop")) {
        if (MR::sendMsgEnemyAttackMaximum(pReceiver, pSender)) {
            return true;
        }

        if (MR::sendArbitraryMsg(ACTMES_KOOPA_HIP_DROP_ATTACK, pReceiver, pSender)) {
            return true;
        }
    }

    if (KoopaFunction::tryKoopaPushPlayer(pSender, pReceiver)) {
        return false;
    }

    return KoopaFunction::tryKoopaBodyAttackPlayerMaximum(pSender, pReceiver);
}

bool KoopaStateAttackHipDrop::isDamage() const {
    return isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvDamage));
}

bool KoopaStateAttackHipDrop::isEnableGuard() const {
    if (isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvRun)) ||
        isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpStart)) ||
        isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpUp)) ||
        isNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvLand))) {
        return true;
    }

    return false;
}

void KoopaStateAttackHipDrop::exeRun() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Run");
        KoopaFunction::startKoopaCamera(getHost(), "ヒップドロップ攻撃");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sParamRunStart);

    if (MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body"))) {
        return;
    }

    if (MR::isBindedWall(getHost())) {
        MR::addVelocityJump(getHost(), ::sRunWallJumpSpeed);
    }

    if ((MR::isNearPlayer(getHost(), ::sDistanceToJump) || MR::isGreaterStep(this, ::sRunStepMax)) && MR::calcGravitySpeed(getHost()) >= 0.0f) {
        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpStart));
    }
}

void KoopaStateAttackHipDrop::exeJumpStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "HipDropJumpStart");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sParamJumpStart);

    if (MR::isBckStopped(getHost())) {
        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpUp));
    }
}

void KoopaStateAttackHipDrop::exeJumpUp() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "HipDropJump");
        MR::startSound(getHost(), "SE_BM_KOOPA_JUMP");

        MR::vecKillElement(getHost()->mVelocity, getHost()->mGravity, &getHost()->mVelocity);
        MR::restrictVelocity(getHost(), ::sJumpUpSpeedFrontMax);
        MR::addVelocityJump(getHost(), ::sJumpUpSpeedUp);

        KoopaFunction::startKoopaCamera(getHost(), "ヒップドロップ攻撃");
    }

    MR::addVelocityToGravity(getHost(), ::sJumpUpGravity);

    MR::turnDirectionToPlayerDegree(getHost(), KoopaFunction::getKoopaFrontPtr(getHost()), ::sJumpUpTurnSpeed);

    if (getHost()->mVelocity.dot(getHost()->mGravity) >= 0.0f) {
        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpWaitAir));
    }
}

void KoopaStateAttackHipDrop::exeJumpWaitAir() {
    if (MR::isFirstStep(this)) {
        MR::zeroVelocity(getHost());
    }

    MR::turnDirectionToPlayerDegree(getHost(), &getHost()->mFront, ::sJumpWaitAirTurnSpeed);

    if (MR::isStep(this, 0)) {
        MR::getPlayerGroundPos(&mGroundPosition);
    }

    if (MR::isStep(this, mAttackDelay)) {
        setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvJumpAttackDown));
    }
}

void KoopaStateAttackHipDrop::exeJumpAttackDown() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "HipDropAttackDown");

        TVec3f difference = mGroundPosition;
        difference.sub(getHost()->mPosition);

        mJumpTime = static_cast< s32 >(difference.length() / 35.0f) + 10;

        MR::normalizeOrZero(&difference);

        difference.x *= 35.0f;
        difference.y *= 35.0f;
        difference.z *= 35.0f;

        MR::setVelocity(getHost(), difference);

        MR::startSound(getHost(), "SE_BV_KOOPA_HIPDROP");
    }

    if (!MR::isBindedGround(getHost()) && !MR::isGreaterStep(this, mJumpTime)) {
        return;
    }

    if (MR::sendMsgEnemyAttackToBindedSensor(getHost(), getHost()->getSensor("Body"))) {
        return;
    }

    if (MR::isBindedGround(getHost())) {
        if (MR::sendMsgToBindedSensor(ACTMES_KOOPA_HIP_DROP_ATTACK, getHost(), getHost()->getSensor("Body"))) {
            MR::startSound(getHost(), "SE_BM_KOOPA_LAND");
            MR::stopScene(15);

            if (MR::sendMsgToBindedSensor(ACTMES_KOOPA_PLATE_DAMAGE, KoopaFunction::getKoopaMessageSensor(getHost()))) {
                MR::zeroVelocity(getHost());

                MR::tryRumblePadAndCameraDistanceVeryStrong(getHost(), 1500.0f, 3000.0f, 2000.0f);

                MR::startSound(getHost(), "SE_OJ_KOOPA_PLATE_LAVA_ST");

                setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvDamage));
            } else {
                MR::tryRumblePadAndCameraDistanceMiddle(getHost(), 1500.0f, 3000.0f, 2000.0f);
            }

            return;
        }
    }

    MR::zeroVelocity(getHost());
    MR::tryRumblePadAndCameraDistanceStrong(getHost(), 1500.0f, 3000.0f, 2000.0f);

    KoopaFunction::emitKoopaShockWave(getHost());

    KoopaFunction::startKoopaCamera(getHost(), "ヒップドロップ着地");
    MR::startSound(getHost(), "SE_BM_KOOPA_LAND");

    setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvLand));
}

void KoopaStateAttackHipDrop::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "HipDropLand");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isBckStopped(getHost())) {
        mAttacks++;

        if (mAttacks >= mMaxAttacks || MR::isPlayerDamaging()) {
            kill();
        } else {
            setNerve(GET_NERVE(KoopaStateAttackHipDrop, KoopaStateAttackHipDropNrvRun));
        }
    }
}

void KoopaStateAttackHipDrop::exeDamage() {
}

KoopaStateAttackHipDrop::~KoopaStateAttackHipDrop() {
}
