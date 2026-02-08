#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "qrcodegen.h"
#include "TinyPngOut.h"

#define SCALE 10

int main()
{
    uint8_t qrData[qrcodegen_BUFFER_LEN_MAX];
    uint8_t tempBuffer[qrcodegen_BUFFER_LEN_MAX];
    bool ok = qrcodegen_encodeText("https://google.com",
        tempBuffer, qrData, qrcodegen_Ecc_MEDIUM,
        qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
        qrcodegen_Mask_AUTO, true);
    if (!ok)
        return 0;
    
    FILE *file = fopen("out.png", "w");
    if (file == NULL)
    {
        printf("failed to create file\n");
        exit(-1);
    }

    int size = qrcodegen_getSize(qrData);
    struct TinyPngOut writer;
    if (TinyPngOut_init(&writer, size*SCALE, size*SCALE, file) != TINYPNGOUT_OK)
    {
        printf("failed to init TinyPngOut writer\n");
        exit(-1);
    }

    uint8_t rgb_black[] = {0,0,0};
    uint8_t rgb_white[] = {255,255,255};
    for (int y = 0; y < size*SCALE; y++) 
    {
        for (int x = 0; x < size*SCALE; x++)
        {
            bool color = qrcodegen_getModule(qrData, x/SCALE, y/SCALE);
            TinyPngOut_write(&writer, color ? rgb_white : rgb_black, 1);
        }
    }


    return 0;
}
