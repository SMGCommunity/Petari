#include "revolution/syn/synprivate.h"

#pragma force_active on
void __SYNSetData(SYNSynth* synth, u8 channel) {
    if (synth->rpn[channel]) {
        u16 parameter = (synth->controller[channel][101] << 8) + synth->controller[channel][100];
        switch (parameter) {
        case 0:
            synth->pitchBendRange[channel] = (synth->controller[channel][6] * 100 + synth->controller[channel][38]) << 16;
            break;
        case 1:
        case 2:
        default:
            break;
        }
    }
}

void __SYNResetController(SYNSynth* synth, u8 channel) {
    u8 volume;
    u8 pan;
    u8 expression;
    s32 i;

    synth->pitchBendRange[channel] = 200 << 16;
    synth->pitchBend[channel] = 0;
    volume = synth->controller[channel][7];
    pan = synth->controller[channel][10];
    expression = synth->controller[channel][11];
    for (i = 0; i < 128; i++) {
        synth->controller[channel][i] = 0;
    }
    __SYNSetController(synth, channel, 7, volume);
    __SYNSetController(synth, channel, 10, pan);
    __SYNSetController(synth, channel, 11, expression);
    __SYNSetController(synth, channel, 91, 0);
    __SYNSetController(synth, channel, 92, 0);
}

void __SYNResetAllControllers(SYNSynth* synth) {
    u32 channel;
    s32 i;
    for (channel = 0; channel < 16; channel++) {
        if ((u8)channel == 9) {
            synth->instrument[(u8)channel] = synth->bankTable[0];
        } else {
            synth->instrument[(u8)channel] = synth->bankTable[1];
        }
        synth->pitchBendRange[(u8)channel] = 200 << 16;
        synth->pitchBend[(u8)channel] = 0;
        for (i = 0; i < 128; i++) {
            synth->controller[(u8)channel][i] = 0;
        }
        __SYNSetController(synth, channel, 7, 100);
        __SYNSetController(synth, channel, 10, 64);
        __SYNSetController(synth, channel, 11, 127);
        __SYNSetController(synth, channel, 91, 0);
        __SYNSetController(synth, channel, 92, 0);
    }
}
