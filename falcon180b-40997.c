//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flip(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to change brightness/contrast
void changeBrightness(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int temp = image[i][j];
            temp = (temp * factor) / 100;
            temp = temp > 255? 255 : temp < 0? 0 : temp;
            image[i][j] = temp;
        }
    }
}

// Function to display the image
void display(int image[HEIGHT][WIDTH]) {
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
    int image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    display(image);

    // Flip the image
    printf("Flipped Image:\n");
    flip(image);
    display(image);

    // Change brightness/contrast
    int factor = 150;
    printf("Changed Brightness/Contrast Image:\n");
    changeBrightness(image, factor);
    display(image);

    return 0;
}