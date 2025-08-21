//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int img[HEIGHT][WIDTH];
    int new_img[HEIGHT][WIDTH];
    
    //initialize image with random values
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            img[i][j] = rand() % 256;
        }
    }
    
    //flip image
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            new_img[i][j] = img[HEIGHT-i-1][WIDTH-j-1];
        }
    }
    
    //adjust brightness and contrast
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            int brightness = (int)(img[i][j] * 1.5);
            int contrast = (int)(brightness * 0.5);
            new_img[i][j] = contrast;
        }
    }
    
    //display original and modified images
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", new_img[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    
    return 0;
}