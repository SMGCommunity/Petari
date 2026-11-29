#include "revolution/syn/synprivate.h"

u32 __SYNMaxVoices;

#pragma force_active on
void __SYNSetVoiceToRelease(SYNVoice* voice, u32 priority) {
    voice->envelopeState = 3;
    voice->releaseState = 3;
    AXSetVoicePriority(voice->axVoice, priority);
}
