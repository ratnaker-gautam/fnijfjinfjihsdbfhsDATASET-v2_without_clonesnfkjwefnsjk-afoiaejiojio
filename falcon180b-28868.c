//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH]; //initialize 2D array to hold image
    int newImage[HEIGHT][WIDTH]; //initialize 2D array to hold new image

    //initialize image with random values
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //print original image
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    //flip image horizontally
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            newImage[i][j] = image[i][WIDTH-j-1];
        }
    }

    //print flipped image
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    //change brightness and contrast
    int brightness = 50;
    int contrast = 25;

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            int newValue = (int)round((double)image[i][j] * (1.0 + contrast/100.0) + brightness);
            if(newValue > 255) {
                newValue = 255;
            } else if(newValue < 0) {
                newValue = 0;
            }
            newImage[i][j] = newValue;
        }
    }

    //print new image with changed brightness and contrast
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}