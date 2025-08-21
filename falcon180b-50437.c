//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    // Declare image data
    unsigned char imageData[WIDTH * HEIGHT];
    
    // Initialize image data
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        imageData[i] = rand() % 256;
    }
    
    // Flip image horizontally
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = imageData[(HEIGHT - i - 1) * WIDTH + j];
            imageData[(HEIGHT - i - 1) * WIDTH + j] = imageData[i * WIDTH + j];
            imageData[i * WIDTH + j] = temp;
        }
    }
    
    // Flip image vertically
    for (int i = 0; i < WIDTH / 2; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int temp = imageData[i * WIDTH + j];
            imageData[i * WIDTH + j] = imageData[(HEIGHT - j - 1) * WIDTH + i];
            imageData[(HEIGHT - j - 1) * WIDTH + i] = temp;
        }
    }
    
    // Change brightness/contrast
    int brightness = 50;
    int contrast = 30;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        imageData[i] = (imageData[i] + brightness) * (100 + contrast) / 100;
    }
    
    // Save image to file
    FILE *fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not create file.\n");
        exit(1);
    }
    
    fwrite(imageData, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
    
    printf("Image processing completed.\n");
    return 0;
}