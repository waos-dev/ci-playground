#include <stdio.h>
#include <CoreMedia/CoreMedia.h>
#include <VideoToolbox/VideoToolbox.h>

int main(void) {
    VTRegisterSupplementalVideoDecoderIfAvailable(kCMVideoCodecType_VP9);
    const char *names[] = {"H264", "HEVC", "VP9", "AV1"};
    CMVideoCodecType codecs[] = {kCMVideoCodecType_H264, kCMVideoCodecType_HEVC,
                                 kCMVideoCodecType_VP9, kCMVideoCodecType_AV1};
    const void *key = kVTVideoDecoderSpecification_RequireHardwareAcceleratedVideoDecoder;
    const void *yes = kCFBooleanTrue;
    CFDictionaryRef hardware = CFDictionaryCreate(NULL, &key, &yes, 1,
        &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    for (int i = 0; i < 4; i++) {
        CMVideoFormatDescriptionRef format = NULL;
        OSStatus made = CMVideoFormatDescriptionCreate(NULL, codecs[i], 1280, 720, NULL, &format);
        for (int h = 0; h < 2; h++) {
            VTDecompressionSessionRef session = NULL;
            OSStatus status = VTDecompressionSessionCreate(NULL, format, h ? hardware : NULL,
                                                           NULL, NULL, &session);
            printf("%s %s: format %d, session %d, hw flag %d\n", names[i],
                   h ? "hardware" : "any", (int)made, (int)status,
                   VTIsHardwareDecodeSupported(codecs[i]));
            if (session) { VTDecompressionSessionInvalidate(session); CFRelease(session); }
        }
    }
    return 0;
}
