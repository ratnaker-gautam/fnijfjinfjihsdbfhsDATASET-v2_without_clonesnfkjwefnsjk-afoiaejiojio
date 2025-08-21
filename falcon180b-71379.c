//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main(int argc, char *argv[]) {
    int i, j, x, y, k;
    int image[HEIGHT][WIDTH]; //initialize image array
    int flipped_image[HEIGHT][WIDTH]; //initialize flipped image array
    int brightness = 0; //initialize brightness value
    int contrast = 0; //initialize contrast value

    //initialize image with random values
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //print original image
    printf("Original Image:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    //prompt user for brightness and contrast values
    printf("\nEnter brightness value (0-100): ");
    scanf("%d", &brightness);
    printf("Enter contrast value (0-100): ");
    scanf("%d", &contrast);

    //perform image flipping
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[i][WIDTH-1-j];
        }
    }

    //perform brightness and contrast adjustments
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            k = ((image[i][j] * (100 + contrast)) / 100) + brightness;
            if(k > 255) {
                k = 255;
            } else if(k < 0) {
                k = 0;
            }
            flipped_image[i][j] = k;
        }
    }

    //print flipped image with adjusted brightness and contrast
    printf("\nFlipped Image with Adjusted Brightness and Contrast:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}