//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define HEIGHT 512
#define WIDTH 512
#define MAX_VALUE 255

// Function to flip the image
void flipImage(unsigned char* image, int height, int width) {
    int i, j;
    for(i=0; i<height/2; i++) {
        for(j=0; j<width; j++) {
            int temp = image[i*width+j];
            image[(height-1-i)*width+j] = temp;
        }
    }
}

// Function to adjust brightness and contrast
void adjustBrightnessContrast(unsigned char* image, int height, int width, int brightness, int contrast) {
    int i, j;
    for(i=0; i<height; i++) {
        for(j=0; j<width; j++) {
            int value = image[i*width+j];
            int newValue = (value*(contrast+100))/255 + brightness;
            if(newValue > MAX_VALUE) {
                newValue = MAX_VALUE;
            } else if(newValue < 0) {
                newValue = 0;
            }
            image[i*width+j] = newValue;
        }
    }
}

int main() {
    unsigned char* image = (unsigned char*)malloc(HEIGHT*WIDTH*sizeof(unsigned char));
    if(image == NULL) {
        printf("Error: Could not allocate memory for image.\n");
        exit(1);
    }

    // Initialize the image with random values
    srand(time(NULL));
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            image[i*WIDTH+j] = rand()%MAX_VALUE;
        }
    }

    // Flip the image
    flipImage(image, HEIGHT, WIDTH);

    // Adjust brightness and contrast
    adjustBrightnessContrast(image, HEIGHT, WIDTH, 50, 150);

    // Save the modified image to a file
    FILE* fp = fopen("modified_image.bmp", "wb");
    if(fp == NULL) {
        printf("Error: Could not open file for writing.\n");
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), HEIGHT*WIDTH, fp);
    fclose(fp);

    printf("Image modified successfully!\n");
    return 0;
}