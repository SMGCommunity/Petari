#include "revolution/mix.h"
#include "revolution/os.h"
#include "revolution/syn/synprivate.h"

SYNVoice* __SYNVoice;
static SYNSynth* __SYNSynthList;

#pragma force_active on
void __SYNRemoveSynthFromList(SYNSynth* synth) {
    SYNSynth* head;
    SYNSynth* tail;
    SYNSynth* current;
    BOOL enabled = OSDisableInterrupts();

    head = NULL;
    tail = NULL;
    for (current = __SYNSynthList; current != NULL; current = current->next) {
        if (current != synth) {
            if (head != NULL) {
                tail->next = current;
                tail = current;
            } else {
                tail = current;
                head = current;
            }
        }
    }

    if (tail != NULL) {
        tail->next = NULL;
    }
    __SYNSynthList = head;
    OSRestoreInterrupts(enabled);
}

void SYNQuitSynth(SYNSynth* synth) {
    u32 i;
    BOOL enabled = OSDisableInterrupts();

    if (synth->voiceCount != 0) {
        for (i = 0; i < __SYNMaxVoices; i++) {
            SYNVoice* voice = &__SYNVoice[i];
            if (voice->synth == synth) {
                MIXReleaseChannel(voice->axVoice);
                AXFreeVoice(voice->axVoice);
                voice->synth = NULL;
            }
        }
    }
    __SYNRemoveSynthFromList(synth);
    OSRestoreInterrupts(enabled);
}

void SYNMidiInput(SYNSynth* synth, u8* input) {
    *synth->midiWrite = input[0];
    synth->midiWrite++;
    *synth->midiWrite = input[1];
    synth->midiWrite++;
    *synth->midiWrite = input[2];
    synth->midiWrite++;
    synth->midiCount++;
}

void SYNSetMasterVolume(SYNSynth* synth, s32 volume) {
    synth->masterVolume = volume << 16;
}
