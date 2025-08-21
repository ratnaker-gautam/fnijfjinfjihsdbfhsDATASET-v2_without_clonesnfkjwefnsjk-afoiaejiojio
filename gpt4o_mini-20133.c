//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_STRING_LENGTH 256
#define IMAGE_WIDTH 100
#define IMAGE_HEIGHT 100

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} Pixel;

typedef struct {
    Pixel pixels[IMAGE_WIDTH][IMAGE_HEIGHT];
} Image;

void initializeImage(Image *img) {
    for (int x = 0; x < IMAGE_WIDTH; x++) {
        for (int y = 0; y < IMAGE_HEIGHT; y++) {
            img->pixels[x][y].red = rand() % 256;
            img->pixels[x][y].green = rand() % 256;
            img->pixels[x][y].blue = rand() % 256;
        }
    }
}

void printImage(const Image *img) {
    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            printf("(%3u,%3u,%3u) ", img->pixels[x][y].red, img->pixels[x][y].green, img->pixels[x][y].blue);
        }
        printf("\n");
    }
}

void embedWatermark(Image *img, const char *watermark) {
    for (int i = 0; i < strlen(watermark); i++) {
        int x = (i % IMAGE_WIDTH);
        int y = (i / IMAGE_WIDTH) % IMAGE_HEIGHT;
        
        if (watermark[i] == '1') {
            img->pixels[x][y].red = (img->pixels[x][y].red & ~1) | 1;   // Set LSB of red channel
        } else {
            img->pixels[x][y].red = (img->pixels[x][y].red & ~1);       // Clear LSB of red channel
        }
    }
}

void extractWatermark(const Image *img, char *watermark) {
    int index = 0;
    for (int y = 0; y < IMAGE_HEIGHT && index < MAX_STRING_LENGTH - 1; y++) {
        for (int x = 0; x < IMAGE_WIDTH && index < MAX_STRING_LENGTH - 1; x++) {
            watermark[index++] = (img->pixels[x][y].red & 1) ? '1' : '0';
        }
    }
    watermark[index] = '\0';
}

int main() {
    srand(42);  // Seed for reproducibility
    Image img;
    char watermark[MAX_STRING_LENGTH];

    initializeImage(&img);
    printf("Original Image:\n");
    printImage(&img);

    const char *myWatermark = "10101010011001100100"; // Example binary watermark
    embedWatermark(&img, myWatermark);
    printf("\nImage after embedding watermark:\n");
    printImage(&img);

    extractWatermark(&img, watermark);
    printf("\nExtracted Watermark: %s\n", watermark);

    return 0;
}