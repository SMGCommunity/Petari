#include "Game/Boss/PoltaWaitStart.hpp"
#include "Game/Boss/Polta.hpp"
#include "Game/Boss/PoltaActionBase.hpp"
#include "Game/Boss/PoltaFunction.hpp"
#include "Game/Util/LiveActorUtil.hpp"

PoltaWaitStart::PoltaWaitStart(Polta* pPolta) : PoltaActionBase("ポルタ開始待ち", pPolta) {
}

void PoltaWaitStart::appear() {
    ActorStateBaseInterface::appear();
    PoltaFunction::killLeftArm(getHost());
    PoltaFunction::killRightArm(getHost());
    MR::hideModel(getHost());
}

PoltaWaitStart::~PoltaWaitStart() {
}
