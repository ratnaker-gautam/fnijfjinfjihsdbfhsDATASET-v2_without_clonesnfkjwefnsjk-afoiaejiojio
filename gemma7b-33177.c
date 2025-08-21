//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

int main()
{
    char watermark[MAX] = "Secret Message";
    int watermark_len = strlen(watermark);

    char image[MAX] = "image.jpg";
    FILE *fp = fopen(image, "rb");

    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    unsigned char buffer[MAX];
    int image_size = fread(buffer, 1, MAX, fp);

    fclose(fp);

    // Calculate the embedding offset
    int offset = image_size - watermark_len;

    // If the offset is negative, the watermark cannot be embedded
    if (offset < 0)
    {
        printf("Error: watermark cannot be embedded\n");
        exit(1);
    }

    // Embed the watermark
    for (int i = 0; i < watermark_len; i++)
    {
        buffer[offset + i] = (buffer[offset + i] ^ watermark[i]);
    }

    // Save the watermarked image
    fp = fopen(image, "wb");

    if (fp == NULL)
    {
        perror("Error writing file");
        exit(1);
    }

    fwrite(buffer, 1, image_size, fp);

    fclose(fp);

    printf("Watermarked image saved as: %s\n", image);

    return 0;
}