//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define W 512
#define H 512

// Function to generate a random number between 0 and 255
int rand_num() {
    return rand() % 256;
}

// Function to add watermark to the image
void add_watermark(int *img, int *watermark, int w, int h) {
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            int pixel = img[i * h + j];
            pixel = pixel + watermark[i * h + j];
            img[i * h + j] = pixel;
        }
    }
}

// Function to generate a random watermark
void generate_watermark(int *watermark, int w, int h) {
    srand(time(NULL));
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            watermark[i * h + j] = rand_num();
        }
    }
}

// Function to display the image
void display_image(int *img, int w, int h) {
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            printf("%d ", img[i * h + j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int img[W * H];
    int watermark[W * H];

    // Generate the image
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            img[i * H + j] = rand_num();
        }
    }

    // Generate the watermark
    generate_watermark(watermark, W, H);

    // Add the watermark to the image
    add_watermark(img, watermark, W, H);

    // Display the watermarked image
    printf("Watermarked image:\n");
    display_image(img, W, H);

    return 0;
}