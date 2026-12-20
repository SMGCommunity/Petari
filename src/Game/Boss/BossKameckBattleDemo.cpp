#include "Game/Boss/BossKameckBattleDemo.hpp"
#include "Game/Boss/BossKameck.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const s32 sAppearKameckTime = 120;
    static const s32 sVs1DemoAppearSeStopTime = 270;
    static const s32 sDeadVoiceSeTiming = 18;
    static const s32 sDeadMotionSeTiming = 150;
    static const s32 sAfterBossBgmTiming = 285;
    static const s32 sAppearPowerStarSeTiming = 345;
    static const s32 sVs2DemoAppearSeStopTime = 155;
    static const s32 sVs2DemoAppearVoiceTiming = 60;
};  // namespace

BossKameckDemoPosition::BossKameckDemoPosition() : LiveActor("キャスト位置") {
    makeActorDead();
}

void BossKameckDemoPosition::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("BossKameckBattleDemo", nullptr, false);

    mCameraInfo = MR::createActorCameraInfo(rIter);

    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckStart");
    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckPowerUp");
    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckDown");
    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckStart2");
    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckPowerUp2");
    MR::initAnimCamera(this, mCameraInfo, "DemoBossKameckDown2");
    MR::invalidateClipping(this);
    makeActorDead();
}

namespace NrvBossKamecBattleDemo {
    NEW_NERVE(BossKameckBattleDemoNrvTryStartDemo, BossKameckBattleDemo, TryStartDemo);
    NEW_NERVE(BossKameckBattleDemoNrvWaitAppearVs1, BossKameckBattleDemo, WaitAppearVs1);
    NEW_NERVE(BossKameckBattleDemoNrvAppearVs1, BossKameckBattleDemo, AppearVs1);
    NEW_NERVE(BossKameckBattleDemoNrvPowerUpVs1, BossKameckBattleDemo, PowerUpVs1);
    NEW_NERVE(BossKameckBattleDemoNrvDownVs1, BossKameckBattleDemo, DownVs1);
    NEW_NERVE(BossKameckBattleDemoNrvWaitAppearVs2, BossKameckBattleDemo, WaitAppearVs2);
    NEW_NERVE(BossKameckBattleDemoNrvAppearVs2, BossKameckBattleDemo, AppearVs2);
    NEW_NERVE(BossKameckBattleDemoNrvPowerUpVs2, BossKameckBattleDemo, PowerUpVs2);
    NEW_NERVE(BossKameckBattleDemoNrvDownVs2, BossKameckBattleDemo, DownVs2);
};  // namespace NrvBossKamecBattleDemo

BossKameckBattleDemo::BossKameckBattleDemo(BossKameck* pBoss, const JMapInfoIter& rIter)
    : BossKameckAction("ボスカメック戦デモ", pBoss), mDemoPos(), mCurDemoName(), mDemoNerve() {
    mDemoPos = new BossKameckDemoPosition();
    mDemoPos->init(rIter);
}

void BossKameckBattleDemo::init() {
    initNerve(GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvAppearVs1));
}

void BossKameckBattleDemo::appear() {
    ActorStateBaseInterface::appear();
    mDemoPos->appear();
}

void BossKameckBattleDemo::kill() {
    ActorStateBaseInterface::kill();
    mDemoPos->kill();
}

void BossKameckBattleDemo::startTryDemo(const char* pName, const Nerve* pNerve) {
    appear();

    if (MR::tryStartDemoMarioPuppetable(getHost(), pName)) {
        MR::overlayWithPreviousScreen(2);
        setNerve(pNerve);
    } else {
        mDemoNerve = pNerve;
        mCurDemoName = pName;
        setNerve(GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvTryStartDemo));
    }
}

void BossKameckBattleDemo::exeTryStartDemo() {
    if (MR::tryStartDemoMarioPuppetable(getHost(), mCurDemoName)) {
        MR::overlayWithPreviousScreen(2);
        setNerve(mDemoNerve);
        mCurDemoName = nullptr;
        mDemoNerve = nullptr;
    }
}

void BossKameckBattleDemo::startDemoAppearVs1() {
    startTryDemo("カメック登場Vs1", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvWaitAppearVs1));
    MR::hideModelAndOnCalcAnim(getHost());
    MR::invalidateShadowAll(getHost());
}

void BossKameckBattleDemo::startDemoAppearVs2() {
    startTryDemo("カメック登場Vs2", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvWaitAppearVs2));
    MR::hideModelAndOnCalcAnim(getHost());
    MR::invalidateShadowAll(getHost());
}

void BossKameckBattleDemo::startDemoPowerUpVs1() {
    startTryDemo("カメックパワーアップVs1", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvPowerUpVs1));
}

void BossKameckBattleDemo::startDemoPowerUpVs2() {
    startTryDemo("カメックパワーアップVs2", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvPowerUpVs2));
}

void BossKameckBattleDemo::startDemoDownVs1() {
    startTryDemo("ボスカメックダウンLv1", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvDownVs1));
}

void BossKameckBattleDemo::startDemoDownVs2() {
    startTryDemo("ボスカメックダウンLv2", GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvDownVs2));
}

void BossKameckBattleDemo::exeWaitAppearVs1() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("BattleWait");
        MR::stopStageBGM(90);
        getHost()->startDemo();
    }

    if (MR::isGreaterStep(this, ::sAppearKameckTime)) {
        setNerve(GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvAppearVs1));
    }
}

void BossKameckBattleDemo::exeAppearVs1() {
    if (MR::isFirstStep(this)) {
        MR::overlayWithPreviousScreen(1);
        MR::showModel(getHost());
        BossKameckDemoPosition* pos = mDemoPos;
        const char* demoName = "DemoBossKameckStart";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, demoName, 0, 1.0f);
        MR::startBck(pos, "DemoBossKameckStart");
        MR::startAction(getHost(), "DemoBossKameckStart");
        MR::startStageBGM("MBGM_BOSS_04", false);
    }

    if (MR::isLessStep(this, ::sVs1DemoAppearSeStopTime)) {
        MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_DEMO_PRE_APPEAR");
    }

    if (MR::isStep(this, ::sVs1DemoAppearSeStopTime)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEMO_SMOKE");
        MR::startSound(getHost(), "SE_BV_KAMECK_APPEAR");
        MR::validateShadowAll(getHost());
    }

    updateCastPose();

    if (MR::isActionEnd(getHost())) {
        BossKameckDemoPosition* pos = mDemoPos;
        MR::endAnimCamera(pos, pos->mCameraInfo, "DemoBossKameckStart", 0, true);
        pos->makeActorDead();
        MR::endDemo(getHost(), "カメック登場Vs1");
        getHost()->endDemo();
        kill();
    }
}

void BossKameckBattleDemo::exeWaitAppearVs2() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("BattleWait");
        MR::stopStageBGM(90);
        getHost()->startDemo();
    }

    if (MR::isGreaterStep(this, ::sAppearKameckTime)) {
        setNerve(GET_NERVE(BossKamecBattleDemo, BossKameckBattleDemoNrvAppearVs2));
    }
}

void BossKameckBattleDemo::exeAppearVs2() {
    if (MR::isFirstStep(this)) {
        MR::overlayWithPreviousScreen(1);
        MR::showModel(getHost());
        BossKameckDemoPosition* pos = mDemoPos;
        const char* demoName = "DemoBossKameckStart2";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, demoName, 0, 1.0f);
        MR::startBck(pos, "DemoBossKameckStart2");
        MR::startAction(getHost(), "DemoBossKameckStart2");
        MR::startStageBGM("MBGM_BOSS_04", false);
    }

    if (MR::isStep(this, ::sVs2DemoAppearVoiceTiming)) {
        MR::startSound(getHost(), "SE_BV_KAMECK_APPEAR");
    }

    if (MR::isLessStep(this, ::sVs2DemoAppearSeStopTime)) {
        MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_DEMO_APPEAR");
    }

    if (MR::isStep(this, ::sVs2DemoAppearSeStopTime)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEMO_APPEA_END");
        MR::validateShadowAll(getHost());
    }

    updateCastPose();

    if (MR::isActionEnd(getHost())) {
        BossKameckDemoPosition* pos = mDemoPos;
        MR::endAnimCamera(pos, pos->mCameraInfo, "DemoBossKameckStart2", 0, true);
        pos->makeActorDead();
        MR::endDemo(getHost(), "カメック登場Vs2");
        getHost()->endDemo();
        kill();
    }
}

void BossKameckBattleDemo::exePowerUpVs1() {
    if (MR::isFirstStep(this)) {
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckPowerUp";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, powerUpName, 0, 1.0f);
        MR::startBck(pos, powerUpName);
        MR::startAction(getHost(), powerUpName);
        MR::startBckPlayer("BattleWait");
        getHost()->startDemo();
    }

    if (MR::isStep(this, 200)) {
        getHost()->startDemoAppearKameck();
    }

    updateCastPose();

    if (MR::isActionEnd(getHost())) {
        MR::endDemo(getHost(), "カメックパワーアップVs1");
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckPowerUp";
        MR::endAnimCamera(pos, pos->mCameraInfo, powerUpName, 0, true);
        pos->makeActorDead();
        getHost()->endDemoAppearKameck();
        getHost()->endDemo();
        kill();
    }
}

void BossKameckBattleDemo::exePowerUpVs2() {
    if (MR::isFirstStep(this)) {
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckPowerUp2";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, powerUpName, 0, 1.0f);
        MR::startBck(pos, powerUpName);
        MR::startAction(getHost(), powerUpName);
        MR::startBckPlayer("BattleWait");
        getHost()->startDemo();
    }

    MR::startLevelSound(getHost(), "SE_BM_LV_KAMECK_DEMO_MOVE");

    if (MR::isStep(this, 200)) {
        getHost()->startDemoAppearKameck();
    }

    updateCastPose();

    if (MR::isActionEnd(getHost())) {
        MR::endDemo(getHost(), "カメックパワーアップVs2");
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckPowerUp2";
        MR::endAnimCamera(pos, pos->mCameraInfo, powerUpName, 0, true);
        pos->makeActorDead();
        getHost()->endDemoAppearKameck();
        getHost()->endDemo();
        kill();
    }
}

void BossKameckBattleDemo::exeDownVs1() {
    if (MR::isFirstStep(this)) {
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckDown";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, powerUpName, 0, 1.0f);
        MR::startBck(pos, powerUpName);
        MR::startAction(getHost(), powerUpName);
        getHost()->deadKameck();
        getHost()->startDemo();
        MR::startBckPlayer("BattleWait");
        MR::stopStageBGM(30);
    }

    updateCastPose();

    if (MR::isStep(this, ::sDeadVoiceSeTiming)) {
        MR::startSound(getHost(), "SE_BV_KAMECK_DEAD");
    }

    if (MR::isStep(this, ::sDeadMotionSeTiming)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEAD");
    }

    if (MR::isStep(this, ::sAfterBossBgmTiming)) {
        MR::startAfterBossBGM();
    }

    if (MR::isStep(this, ::sAppearPowerStarSeTiming)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEMO_STAFF_BREAK");
        MR::startSystemSE("SE_SY_POW_STAR_APPEAR");
    }

    if (MR::isActionEnd(getHost())) {
        MR::endDemo(getHost(), "ボスカメックダウンLv1");
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckDown";
        MR::endAnimCamera(pos, pos->mCameraInfo, powerUpName, 0, true);
        pos->makeActorDead();
        MR::appearPowerStarWithoutDemo(getHost());
        getHost()->endDemo();
        getHost()->kill();
        kill();
    }
}

void BossKameckBattleDemo::exeDownVs2() {
    if (MR::isFirstStep(this)) {
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckDown2";
        pos->makeActorAppeared();
        MR::startAnimCameraTargetSelf(pos, pos->mCameraInfo, powerUpName, 0, 1.0f);
        MR::startBck(pos, powerUpName);
        MR::startAction(getHost(), powerUpName);
        getHost()->deadKameck();
        getHost()->startDemo();
        MR::startBckPlayer("BattleWait");
        MR::stopStageBGM(30);
    }

    updateCastPose();

    if (MR::isStep(this, ::sDeadVoiceSeTiming)) {
        MR::startSound(getHost(), "SE_BV_KAMECK_DEAD");
    }

    if (MR::isStep(this, ::sDeadMotionSeTiming)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEAD");
    }

    if (MR::isStep(this, ::sAfterBossBgmTiming)) {
        MR::startAfterBossBGM();
    }

    if (MR::isStep(this, ::sAppearPowerStarSeTiming)) {
        MR::startSound(getHost(), "SE_BM_KAMECK_DEMO_STAFF_BREAK");
        MR::startSystemSE("SE_SY_POW_STAR_APPEAR");
    }

    if (MR::isActionEnd(getHost())) {
        MR::endDemo(getHost(), "ボスカメックダウンLv2");
        BossKameckDemoPosition* pos = mDemoPos;
        const char* powerUpName = "DemoBossKameckDown2";
        MR::endAnimCamera(pos, pos->mCameraInfo, powerUpName, 0, true);
        pos->makeActorDead();
        MR::appearPowerStarWithoutDemo(getHost());
        getHost()->endDemo();
        getHost()->kill();
        kill();
    }
}

void BossKameckBattleDemo::updateCastPose() {
    mDemoPos->movement();
    mDemoPos->calcAnim();
    MR::setPlayerBaseMtx(MR::getJointMtx(mDemoPos, "MarioPosition"));
    getHost()->setPose(MR::getJointMtx(mDemoPos, "KameckPosition"));
}
