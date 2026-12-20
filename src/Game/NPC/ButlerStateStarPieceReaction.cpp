#include "Game/NPC/ButlerStateStarPieceReaction.hpp"
#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/TalkUtil.hpp"

namespace NrvButlerStateStarPieceReaction {
    NEW_NERVE(ButlerStateStarPieceReactionNrvWait, ButlerStateStarPieceReaction, Wait);
};  // namespace NrvButlerStateStarPieceReaction

ButlerStateStarPieceReaction::ButlerStateStarPieceReaction(LiveActor* pHost, const JMapInfoIter& rIter, const char* pName)
    : ActorStateBase< LiveActor >("バトラースターピース反応", pHost), mTalkMessage(nullptr), _14(false) {
    mTalkMessage = MR::createTalkCtrlDirectOnRootNodeAutomatic(pHost, rIter, pName, TVec3f(0.0f, 180.0f, 0.0f), nullptr);
}

void ButlerStateStarPieceReaction::init() {
    initNerve(GET_NERVE(ButlerStateStarPieceReaction, ButlerStateStarPieceReactionNrvWait));
}

void ButlerStateStarPieceReaction::appear() {
    _14 = true;
    ActorStateBaseInterface::appear();

    setNerve(GET_NERVE(ButlerStateStarPieceReaction, ButlerStateStarPieceReactionNrvWait));
}

void ButlerStateStarPieceReaction::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startBck(getHost(), "StarPieceReaction");
        MR::limitedStarPieceHitSound();
        MR::startSound(getHost(), "SE_SM_BUTLER_ABSORB");
    }

    if (_14) {
        MR::tryTalkForce(mTalkMessage);
    }

    if (MR::isBckStopped(getHost())) {
        kill();
    }
}
