#pragma once

#ifndef SDATA2_ORDER_MASK
#define SDATA2_ORDER_MASK 0xFFF
#endif

// Each bit selects the corresponding constant in the shared pool's original order.
__declspec(weak) void __sdata2_order() {
#if (SDATA2_ORDER_MASK & 0x001)
    (void)1.0f;
#endif
#if (SDATA2_ORDER_MASK & 0x002)
    (void)0.0f;
#endif
#if (SDATA2_ORDER_MASK & 0x004)
    (void)0.000003814697265625f;
#endif
#if (SDATA2_ORDER_MASK & 0x008)
    (void)-0.000003814697265625f;
#endif
#if (SDATA2_ORDER_MASK & 0x010)
    (void)0.5f;
#endif
#if (SDATA2_ORDER_MASK & 0x020)
    (void)3.0f;
#endif
#if (SDATA2_ORDER_MASK & 0x040)
    (void)-1.0f;
#endif
#if (SDATA2_ORDER_MASK & 0x080)
    (void)3.1415927410125732f;
#endif
#if (SDATA2_ORDER_MASK & 0x100)
    (void)1023.5f;
#endif
#if (SDATA2_ORDER_MASK & 0x200)
    (void)1.5707963705062866f;
#endif
#if (SDATA2_ORDER_MASK & 0x400)
    (void)2.0f;
#endif
#if (SDATA2_ORDER_MASK & 0x800)
    (void)-1.5707963705062866f;
#endif
}
