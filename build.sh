#!/bin/sh
# Build the CS104 ASDU decode fuzz harness against a lib60870 checkout.
# usage: ./build.sh /path/to/lib60870
set -e
LIB="${1:?usage: ./build.sh /path/to/lib60870}"
SRC="$LIB/lib60870-C/src"
CFG="$LIB/lib60870-C/config"
CC="${CC:-clang}"
"$CC" -g -O1 -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
  -I"$SRC/inc/api" -I"$SRC/inc/internal" -I"$SRC/hal/inc" -I"$SRC/common/inc" -I"$CFG" \
  fuzz_asdu.c \
  "$SRC/iec60870/cs101/cs101_asdu.c" \
  "$SRC/iec60870/cs101/cs101_information_objects.c" \
  "$SRC/iec60870/cs101/cs101_bcr.c" \
  "$SRC/iec60870/apl/cpXXtime2a.c" \
  "$SRC/iec60870/lib60870_common.c" \
  "$SRC/iec60870/frame.c" \
  "$SRC/iec60870/link_layer/buffer_frame.c" \
  "$SRC/hal/memory/lib_memory.c" \
  "$SRC/common/linked_list.c" \
  -o fuzz_asdu
echo "built ./fuzz_asdu"
