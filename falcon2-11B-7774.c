//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>

int main() {
    int width = 10;
    int height = 10;
    int pixels[width*height];
    int i;
    
    printf("Creating pixel art...\n");
    for (i = 0; i < width*height; i++) {
        pixels[i] = 0;
    }
    
    // Set some pixels to 1
    for (i = 0; i < width; i++) {
        pixels[i*height + i] = 1;
    }
    
    // Draw a line
    for (i = 1; i < width-1; i++) {
        pixels[i*height + i] = 1;
    }
    
    // Draw a rectangle
    for (i = 0; i < width-1; i++) {
        pixels[i*height + i] = 1;
        pixels[i*height + i+1] = 1;
    }
    
    // Draw a circle
    for (i = 0; i < width*height; i++) {
        if (i <= (width-1)*height && i >= width*height-width*height) {
            pixels[i] = 1;
        }
    }
    
    // Print the pixel art
    printf("Pixel art:\n");
    for (i = 0; i < width*height; i++) {
        if (pixels[i]) {
            printf("X");
        } else {
            printf(".");
        }
    }
    
    printf("\n");
    
    return 0;
}