//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WATERMARK_SIZE 100
#define IMAGE_SIZE 512

// Function to generate a random watermark
void generate_watermark(char watermark[WATERMARK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 26 + 'a';
    }
    watermark[WATERMARK_SIZE - 1] = '\0';
}

// Function to embed the watermark in the image
void embed_watermark(char* image_data, char watermark[WATERMARK_SIZE]) {
    int image_size = strlen(image_data);
    int watermark_size = strlen(watermark);
    int offset = image_size / 2 - watermark_size / 2;

    for (int i = 0; i < watermark_size; i++) {
        image_data[offset + i] ^= watermark[i];
    }
}

// Function to extract the watermark from the image
char* extract_watermark(char* image_data) {
    int image_size = strlen(image_data);
    char watermark[WATERMARK_SIZE];

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = image_data[i] ^ image_data[image_size - 1 - i];
    }

    return strdup(watermark);
}

int main() {
    // Generate random image data
    char image_data[IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image_data[i] = rand() % 26 + 'a';
    }
    image_data[IMAGE_SIZE - 1] = '\0';

    // Generate random watermark
    char watermark[WATERMARK_SIZE];
    generate_watermark(watermark);

    // Embed the watermark in the image data
    embed_watermark(image_data, watermark);

    // Print the watermarked image data
    printf("Watermarked image data:\n%s\n", image_data);

    // Extract the watermark from the image data
    char* extracted_watermark = extract_watermark(image_data);

    // Print the extracted watermark
    printf("Extracted watermark: %s\n", extracted_watermark);

    return 0;
}