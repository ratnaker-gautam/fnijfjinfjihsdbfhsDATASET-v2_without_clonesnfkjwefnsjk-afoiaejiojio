//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WATERMARK_LEN 256

typedef struct Watermark
{
    char data[MAX_WATERMARK_LEN];
    int size;
} Watermark;

Watermark watermark_create(char *data, int size)
{
    Watermark watermark;

    watermark.size = size;
    memcpy(watermark.data, data, size);

    return watermark;
}

void watermark_embed(Watermark watermark, int index, int value)
{
    int i;

    for (i = 0; i < watermark.size; i++)
    {
        if (i == index)
        {
            watermark.data[i] = ( watermark.data[i] & 0x7F) | (value & 0x7F);
        }
    }
}

void watermark_extract(Watermark watermark, int index)
{
    int value = (watermark.data[index] & 0x7F) & 0x7F;

    printf("Watermarked value at index %d: %d\n", index, value);
}

int main()
{
    char watermark_data[] = "Secret message";
    int watermark_size = strlen(watermark_data) + 1;

    Watermark watermark = watermark_create(watermark_data, watermark_size);

     watermark_embed(watermark, 10, 12);
    watermark_embed(watermark, 20, 24);

    watermark_extract(watermark, 10);
    watermark_extract(watermark, 20);

    return 0;
}