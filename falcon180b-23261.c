//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 60

// Function to print ASCII art
void print_ascii_art(char image[HEIGHT][WIDTH], int x, int y) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] == '1') {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Read input image from file
    FILE *fp = fopen("input.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char image[HEIGHT][WIDTH];
    fread(image, sizeof(char), HEIGHT * WIDTH, fp);
    fclose(fp);

    // Convert BMP to ASCII art
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int gray_level = (int) image[i][j];
            if (gray_level > 127) {
                image[i][j] = '1';
            } else {
                image[i][j] = '0';
            }
        }
    }

    // Print ASCII art
    print_ascii_art(image, 0, 0);

    return 0;
}