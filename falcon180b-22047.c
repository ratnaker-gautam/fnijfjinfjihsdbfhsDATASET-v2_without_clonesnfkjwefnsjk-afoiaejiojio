//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH  100
#define HEIGHT 100

int main() {
    int image[WIDTH][HEIGHT];
    int new_image[WIDTH][HEIGHT];
    int i, j;

    // Initialize the image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip the image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            new_image[i][j] = image[HEIGHT - j][i];
        }
    }

    // Display the flipped image
    printf("\nFlipped Image:\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    // Change the brightness of the image
    int brightness;
    printf("\nEnter the brightness level (0-100): ");
    scanf("%d", &brightness);

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            new_image[i][j] = brightness * image[i][j] / 100;
        }
    }

    // Display the brightened image
    printf("\nBrightened Image:\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    // Change the contrast of the image
    int contrast;
    printf("\nEnter the contrast level (0-100): ");
    scanf("%d", &contrast);

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            new_image[i][j] = (contrast * (image[i][j] - 128) + 128);
        }
    }

    // Display the contrasted image
    printf("\nContrasted Image:\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}