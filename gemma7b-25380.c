//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WATERMARK_LENGTH 1024

int main()
{
    char watermark[MAX_WATERMARK_LENGTH];
    sprintf(watermark, "This is a secret watermark message!");

    char image[1024] = "image.jpg";

    int image_size = readImageSize(image);

    int watermark_size = strlen(watermark);

    if (watermark_size > image_size)
    {
        printf("Error: watermark is too long for the image.\n");
        return 1;
    }

    embedWatermark(image, watermark, image_size, watermark_size);

    printf("Watermark successfully embedded.\n");

    return 0;
}

int readImageSize(char *image_file)
{
    FILE *fp = fopen(image_file, "rb");

    if (fp == NULL)
    {
        return -1;
    }

    fseek(fp, 0L, SEEK_END);
    long image_size = ftell(fp);

    fclose(fp);

    return image_size;
}

void embedWatermark(char *image, char *watermark, int image_size, int watermark_size)
{
    int i, j;

    for (i = 0; i < watermark_size; i++)
    {
        for (j = 0; j < image_size; j++)
        {
            int pixel = image[j] ^ watermark[i];

            image[j] = pixel;
        }
    }
}