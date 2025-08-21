//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 64

// Function to generate a random watermark
void generate_watermark(char watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 26 + 'a';
    }
    watermark[WATERMARK_SIZE - 1] = '\0';
}

// Function to embed the watermark in the image
void embed_watermark(char* image, char* watermark) {
    int image_size = strlen(image);
    int watermark_size = strlen(watermark);
    int position = 0;

    while (position < image_size - watermark_size) {
        for (int i = 0; i < watermark_size; i++) {
            image[position + i] ^= watermark[i];
        }
        position += watermark_size;
    }
}

// Function to extract the watermark from the image
char* extract_watermark(char* image) {
    int image_size = strlen(image);
    int watermark_size = WATERMARK_SIZE;
    char* watermark = malloc(watermark_size + 1);

    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = image[i] ^ image[image_size - watermark_size + i];
    }
    watermark[watermark_size] = '\0';

    return watermark;
}

int main() {
    char image[10000] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed ut libero vel sapien faucibus bibendum. ";
    char watermark[WATERMARK_SIZE];

    generate_watermark(watermark);
    embed_watermark(image, watermark);

    printf("Watermarked image: %s\n", image);

    char* extracted_watermark = extract_watermark(image);
    printf("Extracted watermark: %s\n", extracted_watermark);

    free(extracted_watermark);
    return 0;
}