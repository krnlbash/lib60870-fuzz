#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "iec60870_common.h"
#include "cs101_information_objects.h"
#include "information_objects_internal.h"
static struct sCS101_AppLayerParameters alp = {
    .sizeOfTypeId = 1, .sizeOfVSQ = 1, .sizeOfCOT = 2,
    .originatorAddress = 0, .sizeOfCA = 2, .sizeOfIOA = 3, .maxSizeOfASDU = 249 };
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > 249) return 0;
    /* Size the buffer to the message so ASan's redzone flags any over-read,
       the way the real socket receive buffer would expose it. */
    uint8_t *buf = (uint8_t*)malloc(size ? size : 1);
    if (!buf) return 0;
    memcpy(buf, data, size);
    CS101_ASDU asdu = CS101_ASDU_createFromBuffer(&alp, buf, (int)size);
    if (asdu == NULL) { free(buf); return 0; }
    int n = CS101_ASDU_getNumberOfElements(asdu);
    union uInformationObject _io;
    for (int i = 0; i < n; i++) {
        InformationObject io = CS101_ASDU_getElementEx(asdu, (InformationObject)&_io, i);
        if (io) { (void)InformationObject_getObjectAddress(io); (void)InformationObject_getType(io); }
    }
    (void)CS101_ASDU_getTypeID(asdu); (void)CS101_ASDU_getCOT(asdu);
    (void)CS101_ASDU_getCA(asdu); (void)CS101_ASDU_getOA(asdu);
    (void)CS101_ASDU_isTest(asdu); (void)CS101_ASDU_isNegative(asdu);
    CS101_ASDU_destroy(asdu);
    free(buf);
    return 0;
}
