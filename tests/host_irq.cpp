#include "HdefIrq.hpp"
#include <cassert>
#include <cstdint>
#include <cstring>
int main() {
    unsigned char bar[0x1100]{};
    unsigned reads = 0;
    auto put = [&](unsigned off, uint32_t value, unsigned width) { std::memcpy(bar+off, &value, width); };
    auto read = [&](unsigned off, unsigned width) { assert(off+width <= sizeof(bar)); ++reads; uint32_t v=0; std::memcpy(&v,bar+off,width); return v; };
    auto r8=[&](unsigned off){return read(off,1);};
    auto r16=[&](unsigned off){return read(off,2);};
    auto r32=[&](unsigned off){return read(off,4);};
    HdefIrq::Snapshot s{};
    assert(!HdefIrq::collect(0x10,0,r8,r16,r32,s)); assert(reads==0);
    put(0,0x2100,2); put(8,1,4); put(0x20,0xc0000007,4); put(0x24,0xc0000002,4);
    put(0x5d,5,1); put(0x4d,1,1); put(0x0e,1,2); put(0x0c,1,2);
    put(0x80,0x04000002,4); put(0xa0,0x18000000,4);
    put(0x1000,0x00030000,4); put(0x1004,0x40000000,4); put(0x1008,0,4);
    assert(HdefIrq::collect(sizeof(bar),0x1000,r8,r16,r32,s));
    assert(s.count==3 && s.run==1 && s.complete==1 && s.fifo==2 && s.descriptor==2);
    assert(s.rirbsts==5 && s.corbsts==1 && s.ppValid && s.ppctl==0x40000000);
    assert(HdefIrq::collect(sizeof(bar),0x1100,r8,r16,r32,s) && !s.ppValid);
    put(0x24,UINT32_MAX,4); assert(!HdefIrq::collect(sizeof(bar),0,r8,r16,r32,s));
    put(0x24,0,4); put(8,0,4); assert(!HdefIrq::collect(sizeof(bar),0,r8,r16,r32,s));
    put(8,1,4); put(0,0xffff,2); assert(!HdefIrq::collect(sizeof(bar),0,r8,r16,r32,s));
    put(0,0x2100,2); assert(!HdefIrq::collect(0xa0,0,r8,r16,r32,s));
}
