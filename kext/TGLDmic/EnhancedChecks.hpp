#pragma once
#include <stdint.h>

// Pure bounds checks, usable by the kext and host tests.
namespace Enhanced {
constexpr bool range32(uint64_t address, uint64_t bytes) {
    return address != 0 && address < 0x100000000ULL &&
           bytes != 0 && bytes <= 0x100000000ULL - address;
}
constexpr bool validPageRange(uint64_t address, uint64_t bytes) {
    return range32(address, bytes) && !(address & 4095u) && !(bytes & 4095u);
}
constexpr bool ipcRequest(uint32_t words, uint32_t declaredBytes) {
    return words >= 2 && words <= 64 && declaredBytes == words * 4;
}
constexpr bool ipcReply(uint32_t bytes, uint64_t capacity) {
    return bytes >= 12 && !(bytes & 3u) && bytes <= capacity;
}
constexpr bool validStream(uint32_t index, uint32_t count, uint32_t tag) {
    return index < count && index < 30 && tag >= 1 && tag <= 15;
}
}
