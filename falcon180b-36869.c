//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 500
#define HEIGHT 500

int main() {
    int image[WIDTH][HEIGHT];
    int new_image[WIDTH][HEIGHT];
    int i, j, k;
    double brightness, contrast;

    //Fill the image with random values
    for(i=0; i<WIDTH; i++) {
        for(j=0; j<HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    //Flip the image horizontally
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            new_image[i][j] = image[WIDTH-j-1][i];
        }
    }

    //Flip the image vertically
    for(i=0; i<WIDTH; i++) {
        for(j=0; j<HEIGHT; j++) {
            new_image[i][j] = image[i][HEIGHT-j-1];
        }
    }

    //Change brightness
    printf("Enter brightness value (0-1): ");
    scanf("%lf", &brightness);
    for(i=0; i<WIDTH; i++) {
        for(j=0; j<HEIGHT; j++) {
            new_image[i][j] = (int)((double)new_image[i][j] * brightness);
        }
    }

    //Change contrast
    printf("Enter contrast value (0-1): ");
    scanf("%lf", &contrast);
    for(i=0; i<WIDTH; i++) {
        for(j=0; j<HEIGHT; j++) {
            new_image[i][j] = (int)((double)new_image[i][j] * contrast);
        }
    }

    //Display the new image
    for(i=0; i<WIDTH; i++) {
        for(j=0; j<HEIGHT; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}