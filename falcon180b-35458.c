//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

// Function to generate a random number between 0 and 1
double rand_double() {
    return rand() / (double) RAND_MAX;
}

// Function to generate a random seed value
int rand_seed() {
    return rand();
}

// Function to generate a random image
void generate_image(unsigned char* image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % MAX_VALUE;
    }
}

// Function to embed a watermark into the image
void embed_watermark(unsigned char* image, unsigned char* watermark) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (image[i] > 128) {
            image[i] -= 1;
        } else {
            image[i] += 1;
        }
    }

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (watermark[i % 8] == 1) {
            image[i] += 32;
        }
    }
}

// Function to extract the watermark from the image
int extract_watermark(unsigned char* image) {
    int count = 0;

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (image[i] > 128) {
            count++;
        }
    }

    return count;
}

int main() {
    srand(time(NULL));

    // Generate a seed value for the random number generator
    int seed = rand_seed();

    // Generate a random image
    unsigned char image[WIDTH * HEIGHT];
    generate_image(image);

    // Generate a random watermark
    unsigned char watermark[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        watermark[i] = rand_double() < 0.5? 1 : 0;
    }

    // Embed the watermark into the image
    embed_watermark(image, watermark);

    // Extract the watermark from the image
    int extracted_watermark = extract_watermark(image);

    // Print the results
    printf("Seed value: %d\n", seed);
    printf("Extracted watermark count: %d\n", extracted_watermark);

    return 0;
}