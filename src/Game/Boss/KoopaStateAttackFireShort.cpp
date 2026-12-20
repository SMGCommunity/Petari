#include "Game/Boss/KoopaStateAttackFireShort.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"

namespace {
    static MR::ActorMoveParam sFallParam = {0.0f, 1.0f, 1.0f, 0.0f};
    // static const s32 sStepEmit = _;
    static const s32 sStepToEmitFire = 1;
    static const s32 sStepToNextAttack = 45;
    static const s32 sStepToNextAttackVs2 = 30;
    static const s32 sStepToNextAttackVs3 = 30;
    static const s32 sStepToNextAttackVs3Angry = 15;
    // static const s32 sFireAttackStep = _;
    static const f32 sTurnSpeed = 2.0f;
};  // namespace

namespace NrvKoopaStateAttackFireShort {
    NEW_NERVE(KoopaStateAttackFireShortNrvStart, KoopaStateAttackFireShort, Start);
    NEW_NERVE(KoopaStateAttackFireShortNrvEmit, KoopaStateAttackFireShort, Emit);
};  // namespace NrvKoopaStateAttackFireShort

KoopaStateAttackFireShort::KoopaStateAttackFireShort(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[ショート炎攻撃]", pKoopa), mFireEmitted(-1), mMaxFire(3), mFireDelay(::sStepToNextAttack) {
}

void KoopaStateAttackFireShort::init() {
    initNerve(GET_NERVE(KoopaStateAttackFireShort, KoopaStateAttackFireShortNrvStart));
}

void KoopaStateAttackFireShort::appear() {
    ActorStateBaseInterface::appear();

    KoopaFunction::startFaceCtrl(getHost());

    mFireEmitted = 0;

    if (KoopaFunction::isKoopaVs1(getHost())) {
        if (KoopaFunction::isKoopaLv2(getHost())) {
            mMaxFire = 3;
        } else {
            mMaxFire = 5;
        }

        mFireDelay = ::sStepToNextAttack;
    } else if (KoopaFunction::isKoopaVs2(getHost())) {
        mMaxFire = 5;
        mFireDelay = ::sStepToNextAttackVs2;
    } else {
        if (KoopaFunction::isKoopaLv2(getHost())) {
            if (KoopaFunction::isKoopaAngry(getHost())) {
                mMaxFire = 5;
                mFireDelay = ::sStepToNextAttackVs3Angry;
            } else {
                mMaxFire = 3;
                mFireDelay = ::sStepToNextAttackVs3;
            }
        } else {
            if (KoopaFunction::isKoopaLv3(getHost())) {
                if (KoopaFunction::isKoopaAngry(getHost())) {
                    mMaxFire = 10;
                } else {
                    mMaxFire = 5;
                }

                mFireDelay = ::sStepToNextAttackVs3Angry;
            } else {
                mMaxFire = 3;
                mFireDelay = ::sStepToNextAttackVs3;
            }
        }
    }

    setNerve(GET_NERVE(KoopaStateAttackFireShort, KoopaStateAttackFireShortNrvStart));
}

void KoopaStateAttackFireShort::exeStart() {
    if (MR::isFirstStep(this)) {
        MR::zeroVelocity(getHost());
        MR::startAction(getHost(), "AttackFireStart");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isActionEnd(getHost())) {
        MR::startAction(getHost(), "AttackFire");
        setNerve(GET_NERVE(KoopaStateAttackFireShort, KoopaStateAttackFireShortNrvEmit));
    }
}

void KoopaStateAttackFireShort::exeEmit() {
    if (MR::isFirstStep(this)) {
        mFireEmitted++;
    }

    MR::turnDirectionToPlayerDegree(getHost(), KoopaFunction::getKoopaFrontPtr(getHost()), ::sTurnSpeed);
    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isStep(this, ::sStepToEmitFire)) {
        if (KoopaFunction::isKoopaVs1(getHost()) && !KoopaFunction::isKoopaLv3(getHost())) {
            KoopaFunction::emitKoopaFireShortSlow(getHost());
        } else if (KoopaFunction::isKoopaVs2(getHost())) {
            KoopaFunction::emitKoopaFireShortCurve(getHost());
        } else {
            KoopaFunction::emitKoopaFireShortFast(getHost());
        }
    }

    if (mFireEmitted < mMaxFire) {
        if (MR::isStep(this, mFireDelay)) {
            setNerve(GET_NERVE(KoopaStateAttackFireShort, KoopaStateAttackFireShortNrvEmit));
        }
    } else if (MR::isGreaterStep(this, 30)) {
        kill();
    }
}

KoopaStateAttackFireShort::~KoopaStateAttackFireShort() {
}
