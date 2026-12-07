#pragma once
#include <stdint.h>

// Read-only, non-atomic HDA snapshot. Caller must verify PCI D0 and memory decode.
namespace HdefIrq {
struct Snapshot {
    uint32_t gctl, intctl, intsts, intstsAfter, count;
    uint32_t run, complete, fifo, descriptor;
    uint32_t ppctl, ppsts;
    uint16_t gcap, wakeen, statests, rirbwp;
    uint8_t corbctl, corbsts, rirbctl, rirbsts;
    bool ppValid;
};

template <typename R8, typename R16, typename R32>
bool collect(uint64_t length, uint32_t pp, R8 r8, R16 r16, R32 r32, Snapshot &s) {
    s = {};
    if (length < 0x80) return false;
    s.gctl = r32(0x08);
    if (s.gctl == UINT32_MAX || !(s.gctl & 1u)) return false;
    s.gcap = r16(0x00);
    if (!s.gcap || s.gcap == UINT16_MAX) return false;
    s.count = ((s.gcap >> 12) & 15u) + ((s.gcap >> 8) & 15u) + ((s.gcap >> 3) & 31u);
    if (!s.count || s.count > 30 || length < 0x80u + 0x20u * s.count) return false;
    s.intctl = r32(0x20); s.intsts = r32(0x24);
    s.wakeen = r16(0x0c); s.statests = r16(0x0e);
    s.corbctl = r8(0x4c); s.corbsts = r8(0x4d);
    s.rirbwp = r16(0x58); s.rirbctl = r8(0x5c); s.rirbsts = r8(0x5d);
    if (s.intctl == UINT32_MAX || s.intsts == UINT32_MAX || s.statests == UINT16_MAX ||
        s.corbsts == UINT8_MAX || s.rirbsts == UINT8_MAX) return false;
    for (uint32_t i = 0; i < s.count; ++i) {
        const uint32_t v = r32(0x80u + 0x20u * i);
        if (v == UINT32_MAX) return false;
        const uint32_t mask = 1u << i;
        if (v & 2u) s.run |= mask;
        if (v & (4u << 24)) s.complete |= mask;
        if (v & (8u << 24)) s.fifo |= mask;
        if (v & (16u << 24)) s.descriptor |= mask;
    }
    if (pp >= 0x80 && !(pp & 3u) && uint64_t(pp) + 12 <= length &&
        ((r32(pp) >> 16) & 0xfffu) == 3u) {
        s.ppctl = r32(pp + 4); s.ppsts = r32(pp + 8);
        s.ppValid = s.ppctl != UINT32_MAX && s.ppsts != UINT32_MAX;
    }
    s.intstsAfter = r32(0x24);
    const uint32_t end = r32(0x08);
    return s.intstsAfter != UINT32_MAX && end != UINT32_MAX && (end & 1u) && r16(0x00) == s.gcap;
}
}
