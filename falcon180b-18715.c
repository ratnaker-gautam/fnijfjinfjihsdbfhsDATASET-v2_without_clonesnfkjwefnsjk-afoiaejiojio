//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VAL 255
#define BITS_PER_PIXEL 8

unsigned char image[WIDTH * HEIGHT];
unsigned char watermark[WIDTH * HEIGHT];

void init_image(void)
{
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i * HEIGHT + j] = rand() % MAX_VAL;
        }
    }
}

void init_watermark(void)
{
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            watermark[i * HEIGHT + j] = rand() % MAX_VAL;
        }
    }
}

void embed_watermark(void)
{
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int diff = abs(image[i * HEIGHT + j] - watermark[i * HEIGHT + j]) / 2;
            image[i * HEIGHT + j] += diff;
        }
    }
}

void extract_watermark(void)
{
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int diff = abs(image[i * HEIGHT + j] - watermark[i * HEIGHT + j]) / 2;
            if (diff > 0) {
                printf("1");
            } else {
                printf("0");
            }
        }
    }
}

int main(void)
{
    init_image();
    init_watermark();
    embed_watermark();
    extract_watermark();
    return 0;
}