#include "Game/Boss/KoopaDemoFallToPlanetVs3Lv3.hpp"
#include "Game/Boss/Koopa.hpp"
#include "Game/Boss/KoopaBattleBase.hpp"
#include "Game/Boss/KoopaFunction.hpp"
#include "Game/Boss/KoopaPlanetShadow.hpp"
#include "Game/Boss/KoopaSwitchKeeper.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/KoopaBattleMapPlanet.hpp"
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
    static const s32 sFallOutsideChangeSun = 266;
    static const s32 sFinalBgmStartStepSub = 250;
    static const s32 sFallDownSeStep2 = 214;
    static const s32 sFallDownSeStep3 = 328;
};  // namespace

namespace NrvKoopaDemoFallToPlanetVs3Lv3 {
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv3NrvWaitFallDemo, KoopaDemoFallToPlanetVs3Lv3, WaitFallDemo);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv3NrvFallOutside, KoopaDemoFallToPlanetVs3Lv3, FallOutside);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv3NrvFallInside, KoopaDemoFallToPlanetVs3Lv3, FallInside);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv3NrvLand, KoopaDemoFallToPlanetVs3Lv3, Land);
    NEW_NERVE(KoopaDemoFallToPlanetVs3Lv3NrvWaitPlayer, KoopaDemoFallToPlanetVs3Lv3, WaitPlayer);
};  // namespace NrvKoopaDemoFallToPlanetVs3Lv3

KoopaDemoFallToPlanetVs3Lv3::KoopaDemoFallToPlanetVs3Lv3(Koopa* pKoopa) : ActorStateBase< Koopa >("Demo[Ｌｖ３惑星まで落下]", pKoopa) {
}

void KoopaDemoFallToPlanetVs3Lv3::init() {
    KoopaFunction::initKoopaCamera(getHost(), "惑星Ｌｖ３内側を落下");
    KoopaFunction::initKoopaAnimCamera(getHost(), "DemoKoopaFallSun");
    initNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv3, KoopaDemoFallToPlanetVs3Lv3NrvWaitFallDemo));
}

void KoopaDemoFallToPlanetVs3Lv3::appear() {
    ActorStateBaseInterface::appear();

    KoopaFunction::getKoopaPlanetShadow(getHost())->kill();
    KoopaFunction::endFaceCtrl(getHost(), -1);
}

void KoopaDemoFallToPlanetVs3Lv3::kill() {
    ActorStateBaseInterface::kill();

    KoopaFunction::endKoopaCamera(getHost(), "惑星Ｌｖ３内側を落下", false);
}

void KoopaDemoFallToPlanetVs3Lv3::exeWaitFallDemo() {
    if (KoopaFunction::tryStartKoopaAndMarioCameraDemo(getHost(), "クッパＶｓ３惑星移動（Ｌｖ２からＬｖ３）", "DemoKoopaFallSun", "デモ中心")) {
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv3, KoopaDemoFallToPlanetVs3Lv3NrvFallOutside));
    }
}

void KoopaDemoFallToPlanetVs3Lv3::exeFallOutside() {
    if (MR::isFirstStep(this)) {
        MR::startBrk(KoopaFunction::getKoopaPlanetLv2(getHost()), "Death");
        MR::showModel(KoopaFunction::getKoopaPlanetLv3(getHost()));
    }

    if (MR::isStep(this, ::sFinalBgmStartStepSub)) {
        MR::startStageBGM("MBGM_BOSS_KOOPA_FINAL", false);
    }

    if (MR::isStep(this, ::sFallOutsideChangeSun)) {
        KoopaFunction::appearKoopaHoleSunPlanetInside(getHost());
        MR::onSwitchDead(KoopaFunction::getKoopaSwitchKeeper(getHost()));
    }

    if (MR::isStep(this, ::sFallOutsideChangeSun + 1)) {
        KoopaFunction::getKoopaPlanet(getHost())->kill();
        KoopaFunction::getKoopaPlanetLv2(getHost())->kill();

        KoopaFunction::killKoopaHoleSunPlanetOutside(getHost());

        MR::offSwitchA(KoopaFunction::getKoopaSwitchKeeper(getHost()));
        MR::onSwitchB(KoopaFunction::getKoopaSwitchKeeper(getHost()));
        MR::offSwitchDead(KoopaFunction::getKoopaSwitchKeeper(getHost()));
    }

    if (MR::isLessStep(this, ::sFallDownSeStep2)) {
        MR::startAtmosphereLevelSE("SE_BM_LV_KOOPA_FALL_SUN_1");
    } else if (MR::isLessStep(this, ::sFallDownSeStep3)) {
        MR::startAtmosphereLevelSE("SE_BM_LV_KOOPA_FALL_SUN_2");
    } else {
        MR::startAtmosphereLevelSE("SE_BM_LV_KOOPA_FALL_SUN_3");
    }

    if (MR::isStep(this, ::sFallDownSeStep3)) {
        MR::startAtmosphereSE("SE_BM_KOOPA_FALL_SUN_3_WIND");
    }

    if (KoopaFunction::tryEndKoopaCameraDemo(getHost(), "クッパＶｓ３惑星移動（Ｌｖ２からＬｖ３）", "DemoKoopaFallSun")) {
        KoopaFunction::setKoopaPos(getHost(), "Ｌｖ３内側（クッパ）");
        MR::setPlayerPosAndWait("Ｌｖ３内側（マリオ）");

        KoopaFunction::startKoopaCamera(getHost(), "惑星Ｌｖ３内側を落下");
        MR::startAction(getHost(), "JumpSoon");

        KoopaFunction::getKoopaPlanetShadow(getHost())->appear();

        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv3, KoopaDemoFallToPlanetVs3Lv3NrvFallInside));
    }
}

void KoopaDemoFallToPlanetVs3Lv3::exeFallInside() {
    MR::startAtmosphereLevelSE("SE_BM_LV_KOOPA_FALL_SUN_1");
    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sFallParam);

    if (MR::isBindedGround(getHost())) {
        MR::zeroVelocity(getHost());
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv3, KoopaDemoFallToPlanetVs3Lv3NrvLand));
    }
}

void KoopaDemoFallToPlanetVs3Lv3::exeLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "Land");
        MR::startSound(getHost(), "SE_BM_KOOPA_FLIP_RECOVER_END");
        MR::startSound(getHost(), "SE_BV_KOOPA_LAND_HEAVY");

        MR::tryRumblePadStrong(getHost(), WPAD_CHAN0);
        MR::shakeCameraNormalStrong();
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(KoopaDemoFallToPlanetVs3Lv3, KoopaDemoFallToPlanetVs3Lv3NrvWaitPlayer));
    }
}

void KoopaDemoFallToPlanetVs3Lv3::exeWaitPlayer() {
    if (MR::isFirstStep(this)) {
        KoopaFunction::startFaceCtrl(getHost());
    }

    MR::moveAndTurnToPlayer(getHost(), &getHost()->mFront, ::sWaitParam);

    if (MR::isOnGroundPlayer()) {
        kill();
    }
}

KoopaDemoFallToPlanetVs3Lv3::~KoopaDemoFallToPlanetVs3Lv3() {
}
