//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 100

int main() {
    int image[SIZE][SIZE];
    int newImage[SIZE][SIZE];
    int i, j, k, l;

    //initialize image
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //print original image
    printf("Original Image:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    //flip image
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            newImage[i][j] = image[SIZE - i - 1][SIZE - j - 1];
        }
    }

    //print flipped image
    printf("\nFlipped Image:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    //change brightness/contrast
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            newImage[i][j] = (int) ((double) image[i][j] * 1.5 + 128);
        }
    }

    //print changed image
    printf("\nChanged Image:\n");
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}