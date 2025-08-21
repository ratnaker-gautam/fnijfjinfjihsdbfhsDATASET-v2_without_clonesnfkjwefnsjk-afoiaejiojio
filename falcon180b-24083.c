//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

#define IMAGE_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    int value;
    int count;
} Element;

void generateRandomMatrix(Element *matrix, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        matrix[i].value = rand() % 256;
        matrix[i].count = 0;
    }
}

void embedWatermark(Element *image, Element *watermark, int size) {
    for (int i = 0; i < size; i++) {
        if (image[i].value == watermark[i].value) {
            image[i].count++;
        }
    }
}

void extractWatermark(Element *image, Element *watermark, int size) {
    for (int i = 0; i < size; i++) {
        if (image[i].count > 0) {
            watermark[i].value = image[i].value;
        }
    }
}

void printMatrix(Element *matrix, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", matrix[i].value);
    }
    printf("\n");
}

int main() {
    Element image[IMAGE_SIZE];
    Element watermark[IMAGE_SIZE];

    generateRandomMatrix(image, IMAGE_SIZE);
    generateRandomMatrix(watermark, IMAGE_SIZE);

    embedWatermark(image, watermark, IMAGE_SIZE);

    printf("Watermarked image:\n");
    printMatrix(image, IMAGE_SIZE);

    Element extractedWatermark[IMAGE_SIZE];
    extractWatermark(image, extractedWatermark, IMAGE_SIZE);

    printf("\nExtracted watermark:\n");
    printMatrix(extractedWatermark, IMAGE_SIZE);

    return 0;
}