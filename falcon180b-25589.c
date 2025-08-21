//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 100
#define WATERMARK_VALUE 0xAB

int main()
{
    unsigned char image[1000000];
    unsigned char watermark[WATERMARK_SIZE];
    int i, j, k, index;

    // Load image file
    FILE* fp = fopen("image.bmp", "rb");
    if (fp == NULL)
    {
        printf("Error loading image file.\n");
        exit(1);
    }
    fread(image, sizeof(unsigned char), 1000000, fp);
    fclose(fp);

    // Generate watermark
    for (i = 0; i < WATERMARK_SIZE; i++)
    {
        watermark[i] = WATERMARK_VALUE;
    }

    // Embed watermark in image
    for (i = 0; i < 1000000; i++)
    {
        if (image[i] == WATERMARK_VALUE)
        {
            continue;
        }
        index = i % WATERMARK_SIZE;
        image[i] = image[i] ^ watermark[index];
    }

    // Save watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL)
    {
        printf("Error saving watermarked image.\n");
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), 1000000, fp);
    fclose(fp);

    printf("Watermarked image saved as watermarked_image.bmp.\n");
    return 0;
}