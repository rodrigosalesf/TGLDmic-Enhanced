#include "EnhancedChecks.hpp"
#include "IpcReplay.hpp"
#include <cassert>
using namespace Enhanced;
int main() {
    assert(range32(0x1000, 4096));
    assert(!range32(0, 4096));
    assert(!range32(0xfffff000ULL, 8192));
    assert(!range32(0x1000, UINT64_MAX));
    assert(validPageRange(0xfffff000ULL, 4096));
    assert(!validPageRange(0x1001, 4096));
    assert(!validPageRange(0x1000, 1));
    assert(ipcRequest(2, 8));
    assert(ipcRequest(64, 256));
    assert(!ipcRequest(65, 260));
    assert(!ipcRequest(2, 12));
    assert(!ipcReply(8, 256));
    assert(!ipcReply(13, 256));
    assert(!ipcReply(260, 256));
    assert(ipcReply(12, 256));
    assert(validStream(8, 9, 9));
    assert(!validStream(9, 9, 10));
    assert(!validStream(0, 1, 0));
    assert(!validStream(30, 31, 1));
    const auto check = [](const IpcMsg &msg) {
        assert(ipcRequest(msg.words, msg.data[0]));
        assert(msg.cmd == msg.data[1]);
    };
    for (auto &m : kIpc_setup) check(m);
    for (auto &m : kIpc_start) check(m);
    for (auto &m : kIpc_stop) check(m);
    for (auto &m : kIpc_teardown) check(m);
}
