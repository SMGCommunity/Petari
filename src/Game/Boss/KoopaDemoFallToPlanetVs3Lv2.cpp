#include "Game/Boss/KoopaDemoFallToPlanetVs3Lv2.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/Boss/KoopaPlanetShadow.hpp"
#include "Game/Boss/KoopaSwitchKeeper.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/KoopaBattleMapPlanet.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static MR::ActorMoveParam sFallParam = {0.0f, 1.0f, 0.98f, 0.0f};
    static MR::ActorMoveParam sWaitParam = {0.0f, 1.0f, 0.9f, 1.0f};
};  // namespace

namespace NrvKoopaDemoFallToPlanetVs3Lv2 {
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv2NrvWaitFall, KoopaDemoFallToPlanetVs3Lv2, WaitFall);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv2NrvDemoFall, KoopaDemoFallToPlanetVs3Lv2, DemoFall);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv2NrvFallToLand, KoopaDemoFallToPlanetVs3Lv2, FallToLand);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv2NrvLand, KoopaDemoFallToPlanetVs3Lv2, Land);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv2NrvWaitPlayer, KoopaDemoFallToPlanetVs3Lv2, WaitPlayer);
};  // namespace NrvKoopaDemoFallToPlanetVs3Lv2

KoopaDemoFallToPlanetVs3Lv2::KoopaDemoFallToPlanetVs3Lv2(Koopa* pKoopa) : ActorStateBase< Koopa >("Demo[Ｌｖ２惑星まで落下]", pKoopa) {
}

void KoopaDemoFallToPlanetVs3Lv2::init() {
    KoopaFunction::initKoopaCamera(getHost(), "惑星Ｌｖ２まで落下（後半）");
    KoopaFunction::initKoopaAnimCamera(getHost(), "DemoKoopaFall");
    initNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv2, KoopaDemoFallToPlanetVs3Lv2NrvWaitFall));
}

void KoopaDemoFallToPlanetVs3Lv2::appear() {
    ActorStateBaseInterface::appear();

    KoopaFunction::getKoopaPlanetShadow(getHost())->kill();

    KoopaFunction::endFaceCtrl(getHost(), -1);
}

void KoopaDemoFallToPlanetVs3Lv2::kill() {
    ActorStateBaseInterface::kill();

    KoopaFunction::endKoopaCamera(getHost(), "惑星Ｌｖ２まで落下（後半）", false);
}

void KoopaDemoFallToPlanetVs3Lv2::exeWaitFall() {
    if (KoopaFunction::tryStartKoopaAndMarioCameraDemo(getHost(), "クッパＶｓ３惑星移動（Ｌｖ１からＬｖ２）", "DemoKoopaFall", "デモ中心")) {
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv2, KoopaDemoFallToPlanetVs3Lv2NrvDemoFall));
    }
}

void KoopaDemoFallToPlanetVs3Lv2::exeDemoFall() {
    if (MR::isFirstStep(this)) {
        MR::startBrk(KoopaFunction::getKoopaPlanet(getHost()), "Death");
    }

    if (KoopaFunction::tryEndKoopaCameraDemo(getHost(), "クッパＶｓ３惑星移動（Ｌｖ１からＬｖ２）", "DemoKoopaFall")) {
        MR::offSwitchB(getHost());
        MR::onSwitchA(KoopaFunction::getKoopaSwitchKeeper(getHost()));
        MR::overlayWithPreviousScreen(2);

        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv2, KoopaDemoFallToPlanetVs3Lv2NrvFallToLand));
    }
}

void KoopaDemoFallToPlanetVs3Lv2::exeFallToLand() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::setKoopaPos(getHost(), "Ｌｖ２開始（クッパ）");
        MR::setPlayerPosAndWait("Ｌｖ２開始（マリオ）");

        KoopaFunction::startKoopaCamera(getHost(), "惑星Ｌｖ２まで落下（後半）");
        MR::startAction(getHost(), "JumpSoon");

        KoopaFunction::getKoopaPlanetShadow(getHost())->appear();
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    MR::startLevelSound(getHost(), "SE_BM_LV_KOOPA_FALL_TO_PLANET");

    if (MR::isBindedGround(getHost())) {
        MR::zeroVelocity(getHost());
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv2, KoopaDemoFallToPlanetVs3Lv2NrvLand));
    }
}

void KoopaDemoFallToPlanetVs3Lv2::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Land");
        MR::startSound(getHost(), "SE_BM_KOOPA_FLIP_RECOVER_END");
        MR::startSound(getHost(), "SE_BV_KOOPA_LAND_HEAVY");

        MR::tryRumblePadStrong(getHost(), WPAD_CHAN0);
        MR::shakeCameraNormalStrong();
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv2, KoopaDemoFallToPlanetVs3Lv2NrvWaitPlayer));
    }
}

void KoopaDemoFallToPlanetVs3Lv2::exeWaitPlayer() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::startFaceCtrl(getHost());
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sWaitParam);

    if (MR::isOnGroundPlayer()) {
        KoopaFunction::startFaceCtrl(getHost());
        kill();
    }
}

KoopaDemoFallToPlanetVs3Lv2::~KoopaDemoFallToPlanetVs3Lv2() {
}
