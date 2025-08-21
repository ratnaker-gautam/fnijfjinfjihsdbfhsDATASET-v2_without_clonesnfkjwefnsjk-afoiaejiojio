//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 768

int main(int argc, char** argv) {
    srand(time(NULL));
    int image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][HEIGHT-j-1];
            image[i][HEIGHT-j-1] = temp;
        }
    }

    // Change the brightness and contrast of the image
    double brightness = 1.5;
    double contrast = 2.0;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int new_value = (int) (image[i][j] * brightness * contrast);
            if (new_value > 255) {
                new_value = 255;
            } else if (new_value < 0) {
                new_value = 0;
            }
            image[i][j] = new_value;
        }
    }

    // Print the modified image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}