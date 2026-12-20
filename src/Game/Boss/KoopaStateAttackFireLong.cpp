#include "Game/Boss/KoopaStateAttackFireLong.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"

namespace {
    static MR::ActorMoveParam sFallParam = {0.0f, 1.0f, 1.0f, 0.0f};
    static const s32 sStepEmit = 15;
    static const s32 sEmitNumMax = 16;
    static const f32 sTurnSpeed = 3.0f;
};  // namespace

namespace NrvKoopaStateAttackFireLong {
    NEW_NERVE(KoopaStateAttackFireLongNrvStart, KoopaStateAttackFireLong, Start);
    NEW_NERVE(KoopaStateAttackFireLongNrvEmit, KoopaStateAttackFireLong, Emit);
};  // namespace NrvKoopaStateAttackFireLong

KoopaStateAttackFireLong::KoopaStateAttackFireLong(Koopa* pKoopa)
    : ActorStateBase< Koopa >("State[炎連弾攻撃]", pKoopa), mMaxFire(::sEmitNumMax), mFireEmitted(-1) {
}

void KoopaStateAttackFireLong::init() {
    initNerve(GET_NERVE(KoopaStateAttackFireLong, KoopaStateAttackFireLongNrvStart));
}

void KoopaStateAttackFireLong::appear() {
    ActorStateBaseInterface::appear();

    KoopaFunction::startFaceCtrl(getHost());

    mFireEmitted = 0;

    setNerve(GET_NERVE(KoopaStateAttackFireLong, KoopaStateAttackFireLongNrvStart));
}

void KoopaStateAttackFireLong::exeStart() {
    if (MR::isFirstStep(this)) {
        MR::zeroVelocity(getHost());
        MR::startAction(getHost(), "AttackFireStart");
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isActionEnd(getHost())) {
        MR::startAction(getHost(), "AttackFire");
        setNerve(GET_NERVE(KoopaStateAttackFireLong, KoopaStateAttackFireLongNrvEmit));
    }
}

void KoopaStateAttackFireLong::exeEmit() {
    if (MR::isFirstStep(this)) {
        mFireEmitted++;
    }

    MR::rotateVecDegree(KoopaFunction::getKoopaFrontPtr(getHost()), getHost()->mGravity, ::sTurnSpeed);
    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isStep(this, 0)) {
        KoopaFunction::emitKoopaFireLongTime(getHost());
    }

    if (MR::isStep(this, ::sStepEmit)) {
        if (mFireEmitted >= mMaxFire) {
            kill();
        } else {
            setNerve(GET_NERVE(KoopaStateAttackFireLong, KoopaStateAttackFireLongNrvEmit));
        }
    }
}

KoopaStateAttackFireLong::~KoopaStateAttackFireLong() {
}
