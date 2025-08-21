//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512
#define BITS_PER_PIXEL 8
#define NUM_PIXELS (WIDTH * HEIGHT)
#define NUM_BYTES (NUM_PIXELS * BITS_PER_PIXEL / 8)
#define WATERMARK_SIZE 100
#define WATERMARK_POSITION (WIDTH / 2) - (WATERMARK_SIZE / 2)

// Function to generate a random watermark
void generate_watermark(char watermark[WATERMARK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 26 + 'a';
    }
    watermark[WATERMARK_SIZE - 1] = '\0';
}

// Function to embed the watermark
void embed_watermark(char* image_data, char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = WATERMARK_POSITION + i;
        int y = WATERMARK_POSITION;
        int offset = (y * WIDTH + x) * BITS_PER_PIXEL;
        int bit = (watermark[i] - 'a') % 2;
        image_data[offset / 8] ^= (bit << (offset % 8));
    }
}

// Function to extract the watermark
void extract_watermark(char* image_data, char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = WATERMARK_POSITION + i;
        int y = WATERMARK_POSITION;
        int offset = (y * WIDTH + x) * BITS_PER_PIXEL;
        int bit = (image_data[offset / 8] >> (offset % 8)) & 1;
        watermark[i] = 'a' + (bit * 2);
    }
    watermark[WATERMARK_SIZE - 1] = '\0';
}

// Function to save the image data to a file
void save_image(char* filename, char* image_data, int size) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not save image to file.\n");
        exit(1);
    }
    fwrite(image_data, size, 1, file);
    fclose(file);
}

// Function to load the image data from a file
void load_image(char* filename, char* image_data) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not load image from file.\n");
        exit(1);
    }
    fread(image_data, NUM_BYTES, 1, file);
    fclose(file);
}

int main() {
    // Generate a random watermark
    char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);

    // Load the image data from a file
    char image_data[NUM_BYTES];
    load_image("image.bin", image_data);

    // Embed the watermark
    embed_watermark(image_data, watermark);

    // Save the watermarked image data to a file
    save_image("watermarked_image.bin", image_data, NUM_BYTES);

    return 0;
}