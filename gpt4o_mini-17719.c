//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

void displayImage(char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", image[i][j]);
        }
        printf("\n");
    }
}

void embedWatermark(char image[HEIGHT][WIDTH], const char *watermark, int x_offset, int y_offset) {
    int watermark_length = strlen(watermark);
    for (int i = 0; i < watermark_length; i++) {
        int x = x_offset + i;
        int y = y_offset;
        if (x < WIDTH && y < HEIGHT) {
            image[y][x] = watermark[i];
        }
    }
}

int main() {
    // Create a mock image of ' ' (spaces)
    char image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = ' ';
        }
    }

    // Display the original image
    printf("Original Image:\n");
    displayImage(image);

    // Watermark settings
    const char *watermark = "WATERMARK";
    int x_offset = 2;
    int y_offset = 5;

    // Check if the watermark can fit in the image at the specified position
    if (x_offset + strlen(watermark) > WIDTH || y_offset >= HEIGHT) {
        printf("Error: Watermark does not fit in the image at the specified position.\n");
        return EXIT_FAILURE;
    }

    // Embed the watermark into the image
    embedWatermark(image, watermark, x_offset, y_offset);

    // Display the image with the watermark
    printf("\nImage After Embedding Watermark:\n");
    displayImage(image);

    return EXIT_SUCCESS;
}