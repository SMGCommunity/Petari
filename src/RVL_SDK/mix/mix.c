#include "revolution/mix.h"

typedef struct MIXChannel {
    /* 0x00 */ AXVPB* voice;
    /* 0x04 */ u32 _04[27];
} MIXChannel;

static MIXChannel* __MIXChannel;

#pragma force_active on
void MIXReleaseChannel(AXVPB* voice) {
    __MIXChannel[voice->index].voice = NULL;
}
