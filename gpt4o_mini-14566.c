//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define IMAGE_WIDTH  10
#define IMAGE_HEIGHT 10
#define WATERMARK_SIZE 5
#define MAX_PIXEL_VALUE 255

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[IMAGE_WIDTH][IMAGE_HEIGHT];
} Image;

void initialize_image(Image *img) {
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            img->pixels[i][j].r = rand() % (MAX_PIXEL_VALUE + 1);
            img->pixels[i][j].g = rand() % (MAX_PIXEL_VALUE + 1);
            img->pixels[i][j].b = rand() % (MAX_PIXEL_VALUE + 1);
        }
    }
}

void print_image(const Image *img) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            printf("(%3d, %3d, %3d) ", img->pixels[j][i].r, img->pixels[j][i].g, img->pixels[j][i].b);
        }
        printf("\n");
    }
    printf("\n");
}

void apply_watermark(Image *img, const char watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            if (watermark[i][j] == '*') {
                img->pixels[i][j].r = (img->pixels[i][j].r > 50) ? img->pixels[i][j].r - 50 : 0;
                img->pixels[i][j].g = (img->pixels[i][j].g > 50) ? img->pixels[i][j].g - 50 : 0;
                img->pixels[i][j].b = (img->pixels[i][j].b > 50) ? img->pixels[i][j].b - 50 : 0;
            }
        }
    }
}

void print_watermark(const char watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%c ", watermark[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(42); // Seed for reproducibility
    Image img;
    char watermark[WATERMARK_SIZE][WATERMARK_SIZE] = {
        {' ', ' ', '*', ' ', ' '},
        {' ', '*', '*', '*', ' '},
        {'*', '*', '*', '*', '*'},
        {' ', '*', '*', '*', ' '},
        {' ', ' ', '*', ' ', ' '}
    };

    initialize_image(&img);
    printf("Original Image:\n");
    print_image(&img);

    printf("Watermark Pattern:\n");
    print_watermark(watermark);

    apply_watermark(&img, watermark);
    printf("Watermarked Image:\n");
    print_image(&img);

    return 0;
}