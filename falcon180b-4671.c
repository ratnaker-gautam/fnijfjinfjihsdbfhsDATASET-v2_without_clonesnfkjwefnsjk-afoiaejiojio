//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int i, j;
    int image[HEIGHT][WIDTH];
    int newImage[HEIGHT][WIDTH];
    int choice;
    float brightness, contrast;
    int flipped = 0;

    //initialize the image with random values
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //display the original image
    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    //ask user for choice
    printf("\nEnter your choice:\n");
    printf("1. Flip Image\n2. Change Brightness\n3. Change Contrast\n");
    scanf("%d", &choice);

    //flipping the image
    if (choice == 1) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH/2; j++) {
                int temp = image[i][j];
                image[i][j] = image[i][WIDTH-j-1];
                image[i][WIDTH-j-1] = temp;
            }
        }
        flipped = 1;
    }

    //changing brightness
    if (choice == 2) {
        printf("Enter brightness value (0-100): ");
        scanf("%f", &brightness);
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                newImage[i][j] = (int)((image[i][j] * brightness / 100.0) + 0.5);
            }
        }
    }

    //changing contrast
    if (choice == 3) {
        printf("Enter contrast value (0-100): ");
        scanf("%f", &contrast);
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                newImage[i][j] = (int)(((image[i][j] - 128) * contrast / 100.0) + 128);
            }
        }
    }

    //display the new image
    printf("\nNew Image:\n");
    if (flipped == 1) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                printf("%d ", newImage[i][j]);
            }
            printf("\n");
        }
    } else {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                printf("%d ", image[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}