//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char *watermarked_image = "watermarked.jpg";
    char *original_image = "original.jpg";

    // Load the original image
    FILE *fp = fopen(original_image, "rb");
    if (fp == NULL)
    {
        return -1;
    }

    // Allocate memory for the watermark image
    unsigned char *buffer = (unsigned char *)malloc(1024);

    // Read the watermark image into the buffer
    int watermark_size = fread(buffer, 1, 1024, fp);
    fclose(fp);

    // Watermark the original image
    watermark_original_image(original_image, watermark_size, buffer);

    // Save the watermarked image
    fp = fopen(watermarked_image, "wb");
    if (fp == NULL)
    {
        return -1;
    }
    fwrite(buffer, 1, watermark_size, fp);
    fclose(fp);

    return 0;
}

void watermark_original_image(char *image_path, int watermark_size, unsigned char *watermark)
{
    // Open the original image file
    FILE *fp = fopen(image_path, "rb");
    if (fp == NULL)
    {
        return;
    }

    // Allocate memory for the watermarked image
    unsigned char *buffer = (unsigned char *)malloc(1024);

    // Read the original image into the buffer
    int image_size = fread(buffer, 1, 1024, fp);
    fclose(fp);

    // Watermark the image
    for (int i = 0; i < watermark_size; i++)
    {
        buffer[image_size - 1 - i] = watermark[i];
    }

    // Save the watermarked image
    fp = fopen(image_path, "wb");
    if (fp == NULL)
    {
        return;
    }
    fwrite(buffer, 1, image_size, fp);
    fclose(fp);
}