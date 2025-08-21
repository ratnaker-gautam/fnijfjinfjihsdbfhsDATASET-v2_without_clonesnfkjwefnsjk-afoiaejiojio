//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

// Define the watermark pattern
#define WATERMARK_PATTERN "My Watermark"
#define WATERMARK_LENGTH (sizeof(WATERMARK_PATTERN) - 1)

int main() {
    unsigned char* image = (unsigned char*)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        printf("Error: Could not allocate memory for image\n");
        return 1;
    }

    // Initialize the image with random values
    srand(time(NULL));
    for (int i = 0; i < WIDTH * HEIGHT * 3; i++) {
        image[i] = rand() % 256;
    }

    // Embed the watermark
    int x = rand() % (WIDTH - WATERMARK_LENGTH);
    int y = rand() % (HEIGHT - WATERMARK_LENGTH);
    for (int i = 0; i < WATERMARK_LENGTH; i++) {
        for (int j = 0; j < WATERMARK_LENGTH; j++) {
            int index = (y + j) * WIDTH * 3 + (x + i) * 3;
            image[index] = WATERMARK_PATTERN[i];
            image[index + 1] = WATERMARK_PATTERN[i];
            image[index + 2] = WATERMARK_PATTERN[i];
        }
    }

    // Save the watermarked image
    FILE* output = fopen("watermarked.bmp", "wb");
    if (!output) {
        printf("Error: Could not open output file\n");
        return 1;
    }
    fprintf(output, "BM\n");
    fprintf(output, "%d %d 0\n", WIDTH, HEIGHT);
    fprintf(output, "24\n");
    fwrite(image, WIDTH * HEIGHT * 3, 1, output);
    fclose(output);

    printf("Watermark embedded successfully!\n");

    free(image);
    return 0;
}