#pragma once

#ifndef SEQ_H
#define SEQ_H

#include "revolution/syn.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SEQSequence SEQSequence;

typedef struct SEQTrack {
    /* 0x00 */ SEQSequence* sequence;
    /* 0x04 */ u8* start;
    /* 0x08 */ u8* end;
    /* 0x0C */ u8* current;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 defaultTicksPerFrame;
    /* 0x1C */ u32 ticksPerFrame;
    /* 0x20 */ u32 delay;
    /* 0x24 */ u32 state;
} SEQTrack;

struct SEQSequence {
    /* 0x0000 */ SEQSequence* next;
    /* 0x0004 */ u32 state;
    /* 0x0008 */ u16 trackCount;
    /* 0x000A */ s16 timeDivision;
    /* 0x000C */ u32 activeTracks;
    /* 0x0010 */ u32 _10;
    /* 0x0014 */ SYNSynth synth;
    /* 0x3150 */ u32 _3150[128];
    /* 0x3350 */ SEQTrack track[];  // Track storage follows the sequence state.
};

void SEQAddSequence(SEQSequence*, void*, void*, u32, u32, u32, u32, u32);
void SEQRemoveSequence(SEQSequence*);
void SEQSetState(SEQSequence*, u32);
void SEQSetVolume(SEQSequence*, s32);

#ifdef __cplusplus
}
#endif

#endif
