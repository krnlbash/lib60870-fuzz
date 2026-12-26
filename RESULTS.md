# Results

2026-12-26. clang 21.1.8, libFuzzer with AddressSanitizer and UBSan, x86-64.

## Control, v2.4.0

Built against v2.4.0 (083dc8e), the seed trips a heap-buffer-overflow in the
information object decoder in a few seconds. It is the class fixed in v2.4.1
(GHSA-7v97-jmwv-w5j7). The seed is an 8 byte ASDU, `11 e0 02 00 4e 68 10 ff`:
TypeID 17, VSQ 0xe0, more elements claimed than the body holds.

My first harness copied the input into a fixed 256 byte stack array and found
nothing on v2.4.0. That was a false pass. Reads past the message stayed inside
valid stack. Allocating the buffer at the message length fixed it. The control
is there to catch exactly this mistake.

## Current code, v2.4_develop (ddc142c)

12,928,431 runs, no crash. Coverage went flat early and stayed there (cov 3493,
ft 15602). The v2.4.0 input replays with no error, so the fix is in. I read this
as the single message decode path being well covered already.

## Limits

- x86-64 only.
- One ASDU per input. The send queues and the APCI frame layer are not touched.
- No crash in this budget is not the same as no bug. It is what I ran, nothing
  more.
