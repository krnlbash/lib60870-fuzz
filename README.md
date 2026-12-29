# lib60870-fuzz

![ci](https://github.com/krnlbash/lib60870-fuzz/actions/workflows/ci.yml/badge.svg)

I went looking for a memory bug in a power grid protocol parser. After 12.9
million runs, I hadn't found one.

That's only worth something if the fuzzer was really looking, so this repo also
ships a bug that was already fixed. If the harness can't find that one, don't
believe anything else it tells you.

## What it's fuzzing

IEC 60870-5-104 is a protocol for controlling power grid and other industrial
equipment over TCP. A CS104 server parses frames straight off the network from
any peer that can reach it, so the parser is worth fuzzing.

A small libFuzzer target for the lib60870-C CS104 server parser. It pushes
fuzzed bytes through the IEC 60870-5-104 application layer decoder with
AddressSanitizer on. That is the code a remote peer hits when it sends a frame
to a CS104 server.

The clean run was on the develop branch, on this one path. I'm publishing the
harness so you can repeat it, or point it at a later version.

## Covered

- `CS101_ASDU_createFromBuffer`, then `CS101_ASDU_getElementEx` on every element.
- The per-type information object decoders behind that call. The 2026
  out-of-bounds reads lived here.
- CS104 default parameters: COT 2, CA 2, IOA 3.

## Not covered

- The send queues, `MessageQueue` and `HighPriorityASDUQueue`.
- The APCI frame layer and the connection state machine.
- CS101 serial sizes and the client decoders.

## Build

Needs clang and a lib60870 checkout.

```
git clone https://github.com/mz-automation/lib60870
./build.sh ./lib60870
```

I tested against `v2.4_develop` (ddc142c) and the old `v2.4.0` (083dc8e).

## Run

```
./fuzz_asdu -max_len=249 corpus
```

## Check the control first

Build against v2.4.0 and run the seed in `corpus/`. ASan should report a
heap-buffer-overflow in the information object decoder
([GHSA-7v97-jmwv-w5j7](https://github.com/mz-automation/lib60870/security/advisories/GHSA-7v97-jmwv-w5j7)).
If it stays quiet, the harness is not reaching the parser, and a clean run on
any version proves nothing.

My first version got this wrong. It copied the frame into a fixed 256 byte stack
array, so reads past the message landed in live stack memory and ASan said
nothing. The known bug looked fixed when it was not. The fix is to allocate the
buffer at the exact message length. Do not drop the control.

## Result

See [RESULTS.md](RESULTS.md).

## License and credit

lib60870-C is MZ Automation's work and is not bundled here. Clone it yourself.
This harness is GPLv3, the same license as lib60870.
