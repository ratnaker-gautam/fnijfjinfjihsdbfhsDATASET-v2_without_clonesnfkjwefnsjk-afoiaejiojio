//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main() {
    srand(time(NULL)); // Initialize random seed
    int image[HEIGHT][WIDTH]; // Initialize image array
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE; // Fill image with random pixel values
        }
    }

    // Display original image
    printf("Original Image:\n");
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip image horizontally
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }

    // Display flipped image
    printf("\nFlipped Image:\n");
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Change brightness/contrast
    double brightness = 1.5;
    double contrast = 2.0;
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            int newValue = (int)round(brightness*image[i][j] + contrast*(MAX_VALUE/2));
            if(newValue > MAX_VALUE) {
                newValue = MAX_VALUE;
            } else if(newValue < 0) {
                newValue = 0;
            }
            image[i][j] = newValue;
        }
    }

    // Display modified image
    printf("\nModified Image:\n");
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}