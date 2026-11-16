# enet

Reliable UDP for games, for [sysl](https://github.com/sysl-lang/sysl), bound to
[ENet](http://enet.bespin.org/).

*An independent sysl package for ENet. It is not affiliated with or endorsed by ENet's authors or trademark holders.*

```
dependencies {
  enet { git = "github.com/sysl-lang/enet", version = "0.1.0" }
}
```

ENet is a thin layer over UDP: a connection, up to 255 channels on it, and a per-packet choice of
reliable (resent until acknowledged, ordered per channel), unreliable (sequenced, droppable) or
unsequenced delivery, with fragmentation, throttling, bandwidth limits and optional compression.

```
import sh.sysl.enet.*

main() -> Result[unit, string]
    initialize().map_err(describe)?

    val s = server(address("127.0.0.1", 7777).map_err(describe)?, 32, 2).map_err(describe)?

    loop
        s.service(10).map_err(describe)? match
            Some(Receive(peer, channel, packet)) ->
                peer.send(channel, packet.bytes().view(), Reliable).map_err(describe)?
            _ -> ()
```

ENet does nothing in the background: every connect, resend and delivery happens inside `service`,
so a program calls it often (a game once a frame with a timeout of 0).

## Install ENet

```
brew install enet              # macOS
sudo apt install libenet-dev   # Debian / Ubuntu
```

The package finds it through `pkg-config` (`libenet`). It is not vendored: ENet is a socket library,
so there is no board it could run on, and the copy a CVE watch cares about is the system's.

Tested against **ENet 1.3.18**.

## What is bound

All 53 `ENET_API` functions of `enet/enet.h` (and the four socket-set macros, through the shim) are bound in `sh.sysl.enet.c`, with every struct
(`Address`, `Buffer`, `Packet`, `Event`, `Peer`, `Host`, `Callbacks`, `Compressor`) laid out field for
field and checked against the header's `sizeof` and `offsetof`.

`sh.sysl.enet` is what an application names: `Host` (a `&Host`, destroyed when dropped), `Peer`,
`Event` (`Connect`, `Disconnect`, `Receive`), `Packet` (a received packet, destroyed when dropped),
`Delivery`, `Address`, and the range coder, CRC32 checksums, custom compressor, interceptor and
checksum callbacks, and the process-wide allocator.

**Deliberately absent**: the fifteen functions `enet.h` declares `extern` rather than `ENET_API`, and the helpers of `list.h` and `callbacks.h`
(`enet_peer_queue_outgoing_command`, `enet_host_bandwidth_throttle`, `enet_protocol_command_size`, ...).
They are the library's protocol internals; a caller cannot build the `ENetOutgoingCommand` they need
and none is required to send or receive. Windows is not covered: `ENetSocket` is bound as the Unix
`int`.

**One line of C**: `c/shim.c` wraps the four `ENET_SOCKETSET_*` macros, which are `FD_SET` and
friends and have no symbol.

## Tests

`sysl test .` runs 54 tests: struct layout against C, and a server and a client in one test on the
loopback interface exchanging reliable, unreliable and unsequenced packets on several channels,
fragmentation, broadcast, disconnect (polite, later, now, reset and timeout), channel and bandwidth
negotiation, compression, checksums, the interceptor, the raw socket layer and the range coder.
Oracles: the CRC-32 check value `0xCBF43926` for `"123456789"` (ENet stores it big-endian), and the
header's own constants and offsets, asked of the C compiler.
