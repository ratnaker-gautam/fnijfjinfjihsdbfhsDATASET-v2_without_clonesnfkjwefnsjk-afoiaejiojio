//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512

#define WATERMARK_WIDTH 128
#define WATERMARK_HEIGHT 128

unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];
unsigned char watermark[WATERMARK_WIDTH * WATERMARK_HEIGHT];

void generate_image() {
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        image[i] = rand() % 256;
    }
}

void generate_watermark() {
    for (int i = 0; i < WATERMARK_WIDTH * WATERMARK_HEIGHT; i++) {
        watermark[i] = rand() % 256;
    }
}

void embed_watermark() {
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        if (image[i] == 0) {
            image[i] = watermark[i % WATERMARK_WIDTH * WATERMARK_HEIGHT];
        }
    }
}

void save_image(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        exit(1);
    }

    fwrite(image, IMAGE_WIDTH * IMAGE_HEIGHT, 1, file);
    fclose(file);
}

int main() {
    srand(time(NULL));

    generate_image();
    generate_watermark();

    embed_watermark();

    save_image("watermarked_image.bin");

    return 0;
}