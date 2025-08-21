//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>

int main()
{
    // Define colors
    const int black = 0;
    const int white = 1;
    const int gray = 2;
    
    // Set width and height of the art
    const int width = 40;
    const int height = 20;
    
    // Initialize array of pixels
    int pixels[width][height];
    
    // Draw the post-apocalyptic scene
    
    // Draw buildings
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            // Draw black building
            if (i == 0 || i == width - 1 || j == 0 || j == height - 1)
                pixels[i][j] = gray;
            else
                pixels[i][j] = black;
        }
    }
    
    // Draw roads
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (i == 0 || i == width - 1 || j == 0 || j == height - 1)
                pixels[i][j] = gray;
            else
                pixels[i][j] = white;
        }
    }
    
    // Draw windows
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (i == 0 || i == width - 1 || j == 0 || j == height - 1)
                pixels[i][j] = white;
            else
                pixels[i][j] = black;
        }
    }
    
    // Print the art
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d", pixels[j][i]);
        }
        printf("\n");
    }
    
    return 0;
}