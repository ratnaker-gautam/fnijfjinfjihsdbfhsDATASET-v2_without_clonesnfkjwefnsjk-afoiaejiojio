//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PIXEL_SIZE 10

int main() {
    int i, j, k;
    char pixel[PIXEL_SIZE][PIXEL_SIZE];
    char image[PIXEL_SIZE * PIXEL_SIZE];

    // Initialize the pixel array with empty spaces
    for (i = 0; i < PIXEL_SIZE; i++) {
        strcpy(pixel[i], " ");
    }

    // Generate the pixel art image
    for (i = 0; i < PIXEL_SIZE; i++) {
        for (j = 0; j < PIXEL_SIZE; j++) {
            if (i == 4 && j == 4) {
                pixel[i][j] = 'C';
            } else if (i == 4 && j == 5) {
                pixel[i][j] = 'a';
            } else if (i == 4 && j == 6) {
                pixel[i][j] = 't';
            } else if (i == 4 && j == 7) {
                pixel[i][j] = '.';
            } else if (i == 4 && j == 8) {
                pixel[i][j] = '.';
            } else if (i == 4 && j == 9) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 4) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 5) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 6) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 7) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 8) {
                pixel[i][j] = '.';
            } else if (i == 5 && j == 9) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 4) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 5) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 6) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 7) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 8) {
                pixel[i][j] = '.';
            } else if (i == 6 && j == 9) {
                pixel[i][j] = '.';
            } else if (i == 7 && j == 4) {
                pixel[i][j] = '.';
            } else if (i == 7 && j == 5) {
                pixel[i][j] = '.';
            } else if (i == 7 && j == 6) {
                pixel[i][j] = '.';
            } else if (i == 7 && j == 7) {
                pixel[i][j] = 'a';
            } else if (i == 7 && j == 8) {
                pixel[i][j] = 't';
            } else if (i == 7 && j == 9) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 4) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 5) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 6) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 7) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 8) {
                pixel[i][j] = '.';
            } else if (i == 8 && j == 9) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 4) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 5) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 6) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 7) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 8) {
                pixel[i][j] = '.';
            } else if (i == 9 && j == 9) {
                pixel[i][j] = 'C';
            }
        }
    }

    // Convert the pixel array to a string and output the image to the console
    for (i = 0; i < PIXEL_SIZE; i++) {
        for (j = 0; j < PIXEL_SIZE; j++) {
            image[i * PIXEL_SIZE + j] = pixel[i][j];
        }
        printf("%s\n", image);
    }

    return 0;
}