#include "revolution/seq.h"
#include "revolution/os.h"

static SEQSequence* __SEQSequenceList;

void __SEQReadHeader(SEQSequence*, void*) NO_INLINE;

#pragma force_active on
void SEQAddSequence(SEQSequence* sequence, void* midi, void* bank, u32 samples, u32 unused, u32 priorityVoiceAlloc, u32 priorityNoteOn,
                    u32 priorityNoteRelease) {
    u32 i;
    BOOL enabled;
    SYNInitSynth(&sequence->synth, bank, samples, unused, priorityVoiceAlloc, priorityNoteOn, priorityNoteRelease);
    sequence->state = 0;
    for (i = 0; i < 128; i++) {
        sequence->_3150[i] = 0;
    }
    __SEQReadHeader(sequence, midi);
    enabled = OSDisableInterrupts();
    if (__SEQSequenceList != NULL) {
        sequence->next = __SEQSequenceList;
    } else {
        sequence->next = NULL;
    }
    __SEQSequenceList = sequence;
    OSRestoreInterrupts(enabled);
}

void SEQRemoveSequence(SEQSequence* sequence) {
    SEQSequence* next;
    SEQSequence* current;
    BOOL enabled = OSDisableInterrupts();
    current = __SEQSequenceList;
    __SEQSequenceList = NULL;
    while (current != NULL) {
        next = current->next;
        if (current != sequence) {
            BOOL innerEnabled = OSDisableInterrupts();
            if (__SEQSequenceList != NULL) {
                current->next = __SEQSequenceList;
            } else {
                current->next = NULL;
            }
            __SEQSequenceList = current;
            OSRestoreInterrupts(innerEnabled);
        }
        current = next;
    }
    OSRestoreInterrupts(enabled);
    SYNQuitSynth(&sequence->synth);
}

void SEQSetVolume(SEQSequence* sequence, s32 volume) {
    SYNSetMasterVolume(&sequence->synth, volume);
}
