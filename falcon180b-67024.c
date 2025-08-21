//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WATERMARK_SIZE 64
#define WATERMARK_MAX_VALUE 255
#define WATERMARK_MIN_VALUE 1
#define WATERMARK_DEFAULT_VALUE 128

#define IMAGE_SIZE 512
#define IMAGE_MAX_VALUE 255
#define IMAGE_MIN_VALUE 0
#define IMAGE_DEFAULT_VALUE 0

void generate_watermark(unsigned char* watermark, int size) {
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        watermark[i] = rand() % WATERMARK_MAX_VALUE + WATERMARK_MIN_VALUE;
    }
}

void apply_watermark(unsigned char* image, unsigned char* watermark, int size) {
    for(int i = 0; i < size; i++) {
        image[i] += watermark[i];
        if(image[i] > WATERMARK_MAX_VALUE) {
            image[i] = WATERMARK_MAX_VALUE;
        } else if(image[i] < WATERMARK_MIN_VALUE) {
            image[i] = WATERMARK_MIN_VALUE;
        }
    }
}

void display_image(unsigned char* image, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", image[i]);
    }
    printf("\n");
}

int main() {
    unsigned char watermark[WATERMARK_SIZE];
    generate_watermark(watermark, WATERMARK_SIZE);

    unsigned char image[IMAGE_SIZE];
    for(int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = IMAGE_DEFAULT_VALUE;
    }

    apply_watermark(image, watermark, WATERMARK_SIZE);

    display_image(image, IMAGE_SIZE);

    return 0;
}