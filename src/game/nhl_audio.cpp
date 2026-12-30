// copy the #include line(s) from the top of generated\game\x86_recomp.57.cpp here
#include "x86_recomp_shared.h"
// IDirectSoundBuffer_SetMixBinVolumes, XDK 3911 form (3 arguments)
X86_FUNC(sub_002A1D8B)
{
    ctx.eax = 0;    // success
    ctx.esp += 16;  // return address + 3 arguments
}

// Unmatched voice setter (probably IDirectSoundBuffer_SetFilter), 2 arguments
X86_FUNC(sub_002A1D53)
{
    ctx.eax = 0;    // success
    ctx.esp += 12;  // return address + 2 arguments
}

X86_EXTERN_FUNC(__imp__sub_000D31B0);

// Skip the NHL 2002 full-screen transition effect, which redraws a stale frame
X86_FUNC(sub_000D31B0)
{
    X86_MEM8(0x2EC11C) = 0;
    __imp__sub_000D31B0(ctx, base);
}

#include <cstring>

X86_EXTERN_FUNC(__imp__sub_000E6D48);

// NHL 2002 loading screen: it expects a 1280-wide back buffer
X86_FUNC(sub_000E6D48)
{
    uint32_t saved = X86_MEM32(0x2CAA5C);   // right-edge margin (float)
    float margin;
    std::memcpy(&margin, &saved, 4);
    margin -= 320.0f;                       // makes the right edge 640 - margin
    uint32_t patched;
    std::memcpy(&patched, &margin, 4);
    X86_MEM32(0x2CAA5C) = patched;
    __imp__sub_000E6D48(ctx, base);
    X86_MEM32(0x2CAA5C) = saved;
}
