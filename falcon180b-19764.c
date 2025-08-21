//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VAL 255

// Function to apply a digital watermark to an image
void applyWatermark(int image[WIDTH][HEIGHT], char watermark[20]) {
    int i, j;
    int r, g, b;

    // Convert the watermark string to RGB values
    for (i = 0; i < strlen(watermark); i++) {
        r = (int) (rand() % MAX_VAL);
        g = (int) (rand() % MAX_VAL);
        b = (int) (rand() % MAX_VAL);

        // Apply the watermark to the image
        for (j = 0; j < 8; j++) {
            if (watermark[i] == '1') {
                image[i][j] = (image[i][j] + r) % MAX_VAL;
            } else {
                image[i][j] = (image[i][j] - r) % MAX_VAL;
            }
        }
    }
}

// Function to display the watermarked image
void displayImage(int image[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int image[WIDTH][HEIGHT];
    char watermark[20] = "Digital Watermark";

    // Initialize the image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VAL;
        }
    }

    // Apply the digital watermark to the image
    applyWatermark(image, watermark);

    // Display the watermarked image
    displayImage(image);

    return 0;
}