//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80 // Width of the ASCII art
#define HEIGHT 50 // Height of the ASCII art

// Function to print the ASCII art
void print_ascii_art(char art[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }
}

// Function to convert image to ASCII art
void image_to_ascii_art(char image[HEIGHT][WIDTH], char art[HEIGHT][WIDTH]) {
    int i, j, k;
    int red, green, blue;
    int gray;

    // Convert each pixel to grayscale
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            red = (int) image[i][j] >> 16 & 0xFF;
            green = (int) image[i][j] >> 8 & 0xFF;
            blue = (int) image[i][j] & 0xFF;

            gray = (red + green + blue) / 3;

            art[i][j] = (char) gray;
        }
    }
}

// Main function
int main() {
    FILE *fp;
    char image[HEIGHT][WIDTH];
    char art[HEIGHT][WIDTH];

    // Open input image file
    fp = fopen("input.png", "rb");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input image data
    fread(image, sizeof(char), HEIGHT * WIDTH, fp);

    // Convert image to ASCII art
    image_to_ascii_art(image, art);

    // Print ASCII art
    print_ascii_art(art);

    return 0;
}