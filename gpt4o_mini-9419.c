//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

#define WATERMARK_SIZE 3

void embed_watermark(uint8_t image[HEIGHT][WIDTH], uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE], int startX, int startY)
{
    for (int i = 0; i < WATERMARK_SIZE; i++)
    {
        for (int j = 0; j < WATERMARK_SIZE; j++)
        {
            if (startX + i < HEIGHT && startY + j < WIDTH)
            {
                // Simple embedding by adding watermark pixel values to image pixel values
                image[startX + i][startY + j] += watermark[i][j];
            }
        }
    }
}

void print_image(uint8_t image[HEIGHT][WIDTH])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

void generate_test_image(uint8_t image[HEIGHT][WIDTH])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            image[i][j] = (i * WIDTH + j) % 256; // Simple gradient for testing
        }
    }
}

void generate_watermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE])
{
    // A simple binary watermark pattern
    for (int i = 0; i < WATERMARK_SIZE; i++)
    {
        for (int j = 0; j < WATERMARK_SIZE; j++)
        {
            watermark[i][j] = (i == j) ? 100 : 0; // Diagonal line for watermark
        }
    }
}

int main(void)
{
    uint8_t image[HEIGHT][WIDTH];
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE];

    generate_test_image(image);
    generate_watermark(watermark);

    printf("Original Image:\n");
    print_image(image);

    embed_watermark(image, watermark, 4, 4);

    printf("\nWatermarked Image:\n");
    print_image(image);

    return 0;
}