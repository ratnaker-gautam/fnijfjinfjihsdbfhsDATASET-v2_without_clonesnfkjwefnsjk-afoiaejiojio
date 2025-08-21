//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define IMAGE_SIZE WIDTH * HEIGHT
#define MAX_VALUE 255

// Function to generate a random number between 0 and 1
double rand_double() {
    return rand() / (double)RAND_MAX;
}

// Function to generate a random value between 0 and 255
int rand_int() {
    return rand() % MAX_VALUE;
}

// Function to generate a random image
void generate_image(unsigned char *image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand_int();
    }
}

// Function to apply the watermark to the image
void apply_watermark(unsigned char *image, int watermark) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (image[i] == MAX_VALUE - watermark) {
            image[i] += watermark;
        }
    }
}

// Function to detect the watermark in the image
bool detect_watermark(unsigned char *image, int watermark) {
    int count = 0;
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (image[i] == MAX_VALUE - watermark) {
            count++;
        }
    }
    return count > 0;
}

int main() {
    srand(time(NULL));

    // Generate the original image
    unsigned char image[IMAGE_SIZE];
    generate_image(image);

    // Apply the watermark
    int watermark = rand_int();
    apply_watermark(image, watermark);

    // Save the watermarked image
    FILE *fp = fopen("watermarked.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    for (int i = 0; i < IMAGE_SIZE; i++) {
        fputc(image[i], fp);
    }
    fclose(fp);

    // Detect the watermark
    int detected_watermark = MAX_VALUE - watermark;
    bool is_watermarked = detect_watermark(image, detected_watermark);
    if (is_watermarked) {
        printf("The image is watermarked with value %d.\n", detected_watermark);
    } else {
        printf("The image is not watermarked.\n");
    }

    return 0;
}