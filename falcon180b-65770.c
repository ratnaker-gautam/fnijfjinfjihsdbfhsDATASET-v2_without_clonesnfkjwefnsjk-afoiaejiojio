//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to change brightness/contrast
void changeBrightnessContrast(int image[HEIGHT][WIDTH], int brightness, int contrast) {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            int pixel = image[i][j];
            int value = (pixel * contrast) + brightness;
            if(value > 255) {
                value = 255;
            } else if(value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];
    
    // Initialize image with some values
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }
    
    // Flip image
    flipImage(image);
    
    // Change brightness/contrast
    changeBrightnessContrast(image, 50, 1.5);
    
    // Print image
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}