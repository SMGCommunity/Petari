#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class Koopa;
class KoopaStateDamageEscape;
class KoopaStateGuard;
class LiveActor;

namespace MR {
    void moveAndTurnToPlayer(LiveActor* pActor, TVec3f* pVec, const MR::ActorMoveParam& rMoveParam) NO_INLINE;
    inline void moveAndTurnToDirection(LiveActor* pActor, TVec3f* pVec, const TVec3f& rVec, const MR::ActorMoveParam& rMoveParam) {
        MR::moveAndTurnToDirection(pActor, pVec, rVec, rMoveParam._0, rMoveParam._4, rMoveParam._8, rMoveParam._C);
    }
    inline bool isInSightFanPlayer(LiveActor* pActor, const TVec3f& rVec, const MR::ActorSightParam& rSightParam) {
        return MR::isInSightFanPlayer(pActor, rVec, rSightParam._0, rSightParam._4, rSightParam._8);
    }
};  // namespace MR

class KoopaBattleBase : public ActorStateBase< Koopa > {
public:
    KoopaBattleBase(const char* pName, Koopa* pKoopa);

    virtual ~KoopaBattleBase();
    virtual void init();
    virtual void kill();

    void updateChasePlayer(const MR::ActorMoveParam& rMoveParam);
    bool updateWander(const MR::ActorMoveParam& rMoveParam);
    bool updateSearch();
    bool updateFind();
    bool updateRecover(const Nerve* pNerve);

    /* 0x10 */ KoopaStateDamageEscape* mStateDamageEscape;
    /* 0x14 */ KoopaStateGuard* mStateGuard;
    /* 0x18 */ s32 mWanderTime;
};
