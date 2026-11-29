#pragma once

#ifndef SYN_H
#define SYN_H

#include "revolution/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SYNSynth SYNSynth;
typedef struct SYNVoice SYNVoice;

struct SYNSynth {
    /* 0x0000 */ SYNSynth* next;
    /* 0x0004 */ u8* bankTable[6];
    /* 0x001C */ u32 samplesWord;
    /* 0x0020 */ u32 samplesByte;
    /* 0x0024 */ u32 samplesNibble;
    /* 0x0028 */ u32 priorityVoiceAlloc;
    /* 0x002C */ u32 priorityNoteOn;
    /* 0x0030 */ u32 priorityNoteRelease;
    /* 0x0034 */ u8* instrument[16];
    /* 0x0074 */ s32 masterVolume;
    /* 0x0078 */ u8 controller[16][128];
    /* 0x0878 */ u8 rpn[16];
    /* 0x0888 */ u8 _888[16];
    /* 0x0898 */ u8 _898[16];
    /* 0x08A8 */ s32 pitchBendRange[16];
    /* 0x08E8 */ s32 pitchBend[16];
    /* 0x0928 */ s32 volume[16];
    /* 0x0968 */ s32 expression[16];
    /* 0x09A8 */ s32 auxAVolume[16];
    /* 0x09E8 */ s32 auxBVolume[16];
    /* 0x0A28 */ u8 midiBuffer[768];
    /* 0x0D28 */ u8* midiWrite;
    /* 0x0D2C */ u32 midiCount;
    /* 0x0D30 */ u32 voiceCount;
    /* 0x0D34 */ SYNVoice* voice[256];
    /* 0x1134 */ SYNVoice* keyVoice[16][128];
    /* 0x3134 */ u32 _3134;
    /* 0x3138 */ u32 _3138;
};

void SYNInitSynth(SYNSynth*, void*, u32, u32, u32, u32, u32);
void SYNQuitSynth(SYNSynth*);
void SYNMidiInput(SYNSynth*, u8*);
void SYNSetMasterVolume(SYNSynth*, s32);

#ifdef __cplusplus
}
#endif

#endif
