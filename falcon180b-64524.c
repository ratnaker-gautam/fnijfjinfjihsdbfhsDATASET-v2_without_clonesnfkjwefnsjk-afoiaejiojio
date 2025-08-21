//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define WATERMARK_WIDTH 64
#define WATERMARK_HEIGHT 64
#define WATERMARK_ALPHA 0.2

unsigned char image[WIDTH * HEIGHT];
unsigned char watermark[WATERMARK_WIDTH * WATERMARK_HEIGHT];

// Generate a random image
void generate_image() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % 256;
    }
}

// Generate a random watermark
void generate_watermark() {
    for (int i = 0; i < WATERMARK_WIDTH * WATERMARK_HEIGHT; i++) {
        watermark[i] = rand() % 256;
    }
}

// Apply the watermark to the image
void watermark_image() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int x = i % WATERMARK_WIDTH;
        int y = i / WATERMARK_WIDTH;
        int offset = y * WATERMARK_WIDTH + x;
        int alpha = WATERMARK_ALPHA * watermark[offset];
        image[i] = (image[i] * (1 - alpha) + watermark[offset]) / (1 - alpha);
    }
}

// Save the watermarked image to a file
void save_image(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    srand(time(NULL));
    generate_image();
    generate_watermark();
    watermark_image();
    save_image("watermarked.png");
    return 0;
}