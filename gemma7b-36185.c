//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SECRET_LEN 1024

int main()
{
    char secret_msg[MAX_SECRET_LEN];
    char watermark[MAX_SECRET_LEN];
    char original_image[MAX_SECRET_LEN];

    // Secret message to be embedded
    strcpy(secret_msg, "Romeo and Juliet forever!");

    // Generate a watermark
    sprintf(watermark, "Watermarked by %s", secret_msg);

    // Embed the watermark into the original image
     EmbedWatermark(original_image, watermark);

    // Display the original image
    DisplayImage(original_image);

    return 0;
}

void EmbedWatermark(char *image, char *watermark)
{
    // Calculate the hash of the watermark
    int watermark_hash = CalculateHash(watermark);

    // Iterate over the image pixels
    for (int i = 0; i < MAX_SECRET_LEN; i++)
    {
        // If the pixel value matches the hash, embed the watermark bit
        if (image[i] == watermark_hash)
        {
            image[i] ^= 0x1F;
        }
    }
}

int CalculateHash(char *str)
{
    int hash = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        hash += str[i] * i;
    }

    return hash;
}

void DisplayImage(char *image)
{
    // Display the image
    printf("Image:");
    for (int i = 0; image[i] != '\0'; i++)
    {
        printf("%c ", image[i]);
    }
    printf("\n");
}