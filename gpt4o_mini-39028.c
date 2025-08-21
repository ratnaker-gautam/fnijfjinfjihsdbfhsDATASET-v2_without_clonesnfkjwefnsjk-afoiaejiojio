//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define WATERMARK_SIZE 32
#define BIT_DEPTH 8

struct Image {
    uint8_t pixels[WIDTH][HEIGHT][3]; // R, G, B channels
};

struct Watermark {
    uint8_t pixels[WATERMARK_SIZE][WATERMARK_SIZE][3]; // R, G, B channels
};

void generate_image(struct Image* img) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            img->pixels[x][y][0] = rand() % 256; // R
            img->pixels[x][y][1] = rand() % 256; // G
            img->pixels[x][y][2] = rand() % 256; // B
        }
    }
}

void generate_watermark(struct Watermark* wm) {
    for (int x = 0; x < WATERMARK_SIZE; x++) {
        for (int y = 0; y < WATERMARK_SIZE; y++) {
            wm->pixels[x][y][0] = (x + y) % 256; // R
            wm->pixels[x][y][1] = (255 - (x + y)) % 256; // G
            wm->pixels[x][y][2] = (x * y) % 256; // B
        }
    }
}

void embed_watermark(struct Image* img, struct Watermark* wm) {
    for (int x = 0; x < WATERMARK_SIZE; x++) {
        for (int y = 0; y < WATERMARK_SIZE; y++) {
            img->pixels[x][y][0] = (img->pixels[x][y][0] + wm->pixels[x][y][0]) / 2;
            img->pixels[x][y][1] = (img->pixels[x][y][1] + wm->pixels[x][y][1]) / 2;
            img->pixels[x][y][2] = (img->pixels[x][y][2] + wm->pixels[x][y][2]) / 2;
        }
    }
}

void print_image(struct Image* img) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("(%3d, %3d, %3d) ", img->pixels[x][y][0], img->pixels[x][y][1], img->pixels[x][y][2]);
        }
        printf("\n");
    }
}

void print_watermark(struct Watermark* wm) {
    for (int x = 0; x < WATERMARK_SIZE; x++) {
        for (int y = 0; y < WATERMARK_SIZE; y++) {
            printf("(%3d, %3d, %3d) ", wm->pixels[x][y][0], wm->pixels[x][y][1], wm->pixels[x][y][2]);
        }
        printf("\n");
    }
}

int main() {
    struct Image img;
    struct Watermark wm;

    printf("Generating random image...\n");
    generate_image(&img);
    
    printf("Generated Image:\n");
    print_image(&img);

    printf("Generating watermark...\n");
    generate_watermark(&wm);
    
    printf("Generated Watermark:\n");
    print_watermark(&wm);

    printf("Embedding watermark into the image...\n");
    embed_watermark(&img, &wm);
    
    printf("Image after embedding watermark:\n");
    print_image(&img);

    printf("Watermarking completed! The image is now altered.\n");

    return 0;
}