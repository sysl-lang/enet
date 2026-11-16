// The four `ENET_SOCKETSET_*` macros, which wrap `FD_ZERO`, `FD_SET`, `FD_CLR` and `FD_ISSET`.
//
// A macro has no symbol, and an `fd_set`'s bit layout differs between Darwin (32-bit words) and Linux
// (`long` words), so no sysl spelling of them would be right on both. This is the only C in the
// package and it is one line a function.

#include <enet/enet.h>

void enet_sysl_socketset_zero(ENetSocketSet *set) { ENET_SOCKETSET_EMPTY(*set); }

void enet_sysl_socketset_add(ENetSocketSet *set, ENetSocket socket) { ENET_SOCKETSET_ADD(*set, socket); }

void enet_sysl_socketset_remove(ENetSocketSet *set, ENetSocket socket) { ENET_SOCKETSET_REMOVE(*set, socket); }

int enet_sysl_socketset_check(ENetSocketSet *set, ENetSocket socket) { return ENET_SOCKETSET_CHECK(*set, socket) ? 1 : 0; }
