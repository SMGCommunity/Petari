#include "Game/Boss/KoopaDemoJumpToPlanet.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/Boss/KoopaPlanetShadow.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sFallParam = {0.0f, 1.0f, 0.98f, 0.0f};
    static MR::ActorMoveParam sWaitParam = {0.0f, 1.0f, 0.9f, 1.0f};
    static const s32 sFallWarpStepVs3 = 90;
};  // namespace

namespace NrvKoopaDemoJumpToPlanet {
    NEW_NERVE(KoopaDemoJumpToPlanetNrvStart, KoopaDemoJumpToPlanet, Start);
    NEW_NERVE(KoopaDemoJumpToPlanetNrvFall, KoopaDemoJumpToPlanet, Fall);
    NEW_NERVE(KoopaDemoJumpToPlanetNrvLand, KoopaDemoJumpToPlanet, Land);
    NEW_NERVE(KoopaDemoJumpToPlanetNrvWaitPlayer, KoopaDemoJumpToPlanet, WaitPlayer);
};  // namespace NrvKoopaDemoJumpToPlanet

KoopaDemoJumpToPlanet::KoopaDemoJumpToPlanet(Koopa* pKoopa) : ActorStateBase< Koopa >("Demo[惑星までジャンプ]", pKoopa) {
}

void KoopaDemoJumpToPlanet::init() {
    KoopaFunction::initKoopaCamera(getHost(), "ウェイト（惑星までジャンプ）");
    KoopaFunction::initKoopaCamera(getHost(), "落下（惑星までジャンプ）");
    KoopaFunction::initKoopaCamera(getHost(), "ワープ後（惑星までジャンプ）");
    initNerve(GET_NERVE(KoopaDemoJumpToPlanet, KoopaDemoJumpToPlanetNrvStart));
}

void KoopaDemoJumpToPlanet::kill() {
    ActorStateBaseInterface::kill();

    KoopaFunction::endKoopaCamera(getHost(), "ウェイト（惑星までジャンプ）", false);
    KoopaFunction::endKoopaCamera(getHost(), "落下（惑星までジャンプ）", false);
    KoopaFunction::endKoopaCamera(getHost(), "ワープ後（惑星までジャンプ）", false);
}

void KoopaDemoJumpToPlanet::startReady() {
    MR::onSwitchB(getHost());
}

void KoopaDemoJumpToPlanet::exeStart() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::setKoopaPos(getHost(), "戦闘開始（クッパ）");
        MR::setPlayerPosAndWait("戦闘開始（マリオ）");

        KoopaFunction::startKoopaCamera(getHost(), "落下（惑星までジャンプ）");
        MR::startAction(getHost(), "JumpSoon");
        KoopaFunction::startFaceCtrl(getHost());

        setNerve(GET_NERVE(KoopaDemoJumpToPlanet, KoopaDemoJumpToPlanetNrvFall));
    }
}

void KoopaDemoJumpToPlanet::exeFall() {
    if (MR::isFirstStep(this) && KoopaFunction::getKoopaPlanetShadow(getHost())) {
        KoopaFunction::getKoopaPlanetShadow(getHost())->appear();
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (KoopaFunction::isKoopaVs3(getHost()) && MR::isStep(this, ::sFallWarpStepVs3)) {
        KoopaFunction::setKoopaPos(getHost(), "Ｌｖ１開始（クッパ）");
        MR::setPlayerPosAndWait("Ｌｖ１開始（マリオ）");

        KoopaFunction::endKoopaCamera(getHost(), "落下（惑星までジャンプ）", false);
        KoopaFunction::startKoopaCamera(getHost(), "ワープ後（惑星までジャンプ）");
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_FALL_TO_PLANET");

    if (MR::isBindedGround(getHost())) {
        MR::zeroVelocity(getHost());

        setNerve(GET_NERVE(KoopaDemoJumpToPlanet, KoopaDemoJumpToPlanetNrvLand));
    }
}

void KoopaDemoJumpToPlanet::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Land");
        MR::startSound(getHost(), "SE_BM_KOOPA_FLIP_RECOVER_END");
        MR::startSound(getHost(), "SE_BV_KOOPA_LAND_HEAVY");

        MR::tryRumblePadStrong(getHost(), WPAD_CHAN0);
        MR::shakeCameraNormalStrong();
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaDemoJumpToPlanet, KoopaDemoJumpToPlanetNrvWaitPlayer));
    }
}

void KoopaDemoJumpToPlanet::exeWaitPlayer() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::startFaceCtrl(getHost());
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sWaitParam);

    if (MR::isOnGroundPlayer()) {
        KoopaFunction::startFaceCtrl(getHost());

        kill();
    }
}

KoopaDemoJumpToPlanet::~KoopaDemoJumpToPlanet() {
}
