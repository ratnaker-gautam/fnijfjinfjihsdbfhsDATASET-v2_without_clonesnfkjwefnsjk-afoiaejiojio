//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

typedef struct {
    unsigned char r, g, b;
} Pixel;

Pixel image[HEIGHT][WIDTH];

// Function to fill the image with random colors
void fillImage(int row, int col) {
    if (row >= HEIGHT) return; // Base case: stop if row reaches HEIGHT
    if (col >= WIDTH) { // Move to the next row
        fillImage(row + 1, 0);
        return;
    }
    image[row][col].r = rand() % 256;
    image[row][col].g = rand() % 256;
    image[row][col].b = rand() % 256;
    fillImage(row, col + 1);
}

// Function to print the image
void printImage(int row, int col) {
    if (row >= HEIGHT) return; // Base case: stop if row reaches HEIGHT
    if (col >= WIDTH) { // Move to the next row
        printf("\n");
        printImage(row + 1, 0);
        return;
    }
    printf("(%d,%d,%d) ", image[row][col].r, image[row][col].g, image[row][col].b);
    printImage(row, col + 1);
}

// Function to invert colors
void invertImage(int row, int col) {
    if (row >= HEIGHT) return; // Base case: stop if row reaches HEIGHT
    if (col >= WIDTH) { // Move to the next row
        invertImage(row + 1, 0);
        return;
    }
    image[row][col].r = 255 - image[row][col].r;
    image[row][col].g = 255 - image[row][col].g;
    image[row][col].b = 255 - image[row][col].b;
    invertImage(row, col + 1);
}

// Function to convert image to grayscale
void convertToGrayscale(int row, int col) {
    if (row >= HEIGHT) return; // Base case: stop if row reaches HEIGHT
    if (col >= WIDTH) { // Move to the next row
        convertToGrayscale(row + 1, 0);
        return;
    }
    unsigned char gray = (image[row][col].r + image[row][col].g + image[row][col].b) / 3;
    image[row][col].r = gray;
    image[row][col].g = gray;
    image[row][col].b = gray;
    convertToGrayscale(row, col + 1);
}

// Main function to demonstrate image operations
int main() {
    srand(time(NULL)); // Seed for random number generation
    fillImage(0, 0); // Fill the image with random colors
    printf("Original Image:\n");
    printImage(0, 0); // Print original image

    // Invert the colors of the image
    invertImage(0, 0);
    printf("\nInverted Image:\n");
    printImage(0, 0); // Print inverted image

    // Convert the image to grayscale
    convertToGrayscale(0, 0);
    printf("\nGrayscale Image:\n");
    printImage(0, 0); // Print grayscale image

    return 0;
}