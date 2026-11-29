#pragma once

#ifndef SYN_PRIVATE_H
#define SYN_PRIVATE_H

#include "revolution/ax.h"
#include "revolution/syn.h"

struct SYNVoice {
    /* 0x00 */ u32 _00;
    /* 0x04 */ AXVPB* axVoice;
    /* 0x08 */ SYNSynth* synth;
    /* 0x0C */ u8 channel;
    /* 0x0D */ u8 key;
    /* 0x0E */ u16 _0E;
    /* 0x10 */ u32 _10[5];
    /* 0x24 */ u32 sustain;
    /* 0x28 */ u32 _28[13];
    /* 0x5C */ u32 envelopeState;
    /* 0x60 */ u32 _60[6];
    /* 0x78 */ u32 releaseState;
    /* 0x7C */ u32 _7C[6];
};

#ifdef __cplusplus
extern "C" {
#endif

extern SYNVoice* __SYNVoice;
extern u32 __SYNMaxVoices;
extern s32 __SYNVolumeAttenuation[128];

void __SYNRemoveSynthFromList(SYNSynth*);
void __SYNSetData(SYNSynth*, u8) NO_INLINE;
void __SYNSetController(SYNSynth*, u8, u8, u8);
void __SYNResetController(SYNSynth*, u8);
void __SYNResetAllControllers(SYNSynth*);
void __SYNSetVoiceToRelease(SYNVoice*, u32);

#ifdef __cplusplus
}
#endif

#endif
