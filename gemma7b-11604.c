//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    char watermark[MAX_SIZE] = "This is my secret watermark";
    char image[MAX_SIZE] = "image.jpg";

    // Read the image file
    FILE *fp = fopen(image, "rb");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Allocate memory for the watermark
    char *w_data = (char *)malloc(MAX_SIZE);

    // Embed the watermark
     EmbedWatermark(watermark, w_data, fp);

    // Close the file
    fclose(fp);

    // Save the watermarked image
    SaveWatermarkedImage(w_data, image);

    return 0;
}

void EmbedWatermark(char *watermark, char *w_data, FILE *fp)
{
    // Calculate the watermark's length
    int watermark_length = strlen(watermark);

    // Read the image file's data
    unsigned char *image_data = (unsigned char *)malloc(MAX_SIZE);
    fread(image_data, MAX_SIZE, 1, fp);

    // Embed the watermark bit by bit
    for (int i = 0; i < watermark_length; i++)
    {
        int watermark_bit = watermark[i] & 0x01;
        int image_bit = image_data[i] & 0x01;

        if (watermark_bit ^ image_bit)
        {
            image_data[i] ^= 0x01;
        }
    }

    // Free the image data memory
    free(image_data);
}

void SaveWatermarkedImage(char *w_data, char *image)
{
    // Open the image file for writing
    FILE *fp = fopen(image, "wb");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Write the watermarked data to the file
    fwrite(w_data, MAX_SIZE, 1, fp);

    // Close the file
    fclose(fp);
}