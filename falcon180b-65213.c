//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define MIN_VALUE 0
#define SCALE_FACTOR 0.1
#define NUM_PIXELS (WIDTH*HEIGHT)

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random string of given length
char* rand_string(int length) {
    char* str = malloc(length + 1);
    for (int i = 0; i < length; i++) {
        str[i] = rand_int(65, 90) + rand_int(97, 122);
    }
    str[length] = '\0';
    return str;
}

// Function to generate a random watermark
void generate_watermark(int watermark[NUM_PIXELS]) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        watermark[i] = rand_int(MIN_VALUE, MAX_VALUE);
    }
}

// Function to embed the watermark into the image
void embed_watermark(int image[NUM_PIXELS], int watermark[NUM_PIXELS]) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        image[i] += watermark[i] * SCALE_FACTOR;
    }
}

// Function to extract the watermark from the image
int* extract_watermark(int image[NUM_PIXELS]) {
    int watermark[NUM_PIXELS];
    for (int i = 0; i < NUM_PIXELS; i++) {
        watermark[i] = image[i] / SCALE_FACTOR;
    }
    return watermark;
}

int main() {
    srand(time(NULL));

    // Generate a random watermark
    int watermark[NUM_PIXELS];
    generate_watermark(watermark);

    // Generate a random image
    int image[NUM_PIXELS];
    for (int i = 0; i < NUM_PIXELS; i++) {
        image[i] = rand_int(MIN_VALUE, MAX_VALUE);
    }

    // Embed the watermark into the image
    embed_watermark(image, watermark);

    // Extract the watermark from the image
    int* extracted_watermark = extract_watermark(image);

    // Print the extracted watermark
    for (int i = 0; i < NUM_PIXELS; i++) {
        printf("%d ", extracted_watermark[i]);
    }

    return 0;
}