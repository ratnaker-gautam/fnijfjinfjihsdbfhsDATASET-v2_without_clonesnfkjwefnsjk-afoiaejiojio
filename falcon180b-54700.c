//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 300
#define WIDTH 300

int main() {
    int image[HEIGHT][WIDTH];
    int new_image[HEIGHT][WIDTH];
    int i, j, k;
    int rows, cols;
    int temp;
    int max_val = 255;
    float scale;

    // Read image from file
    FILE *fp = fopen("image.bmp", "rb");
    fseek(fp, 54, SEEK_SET);
    rows = HEIGHT;
    cols = WIDTH;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            fread(&temp, 1, 1, fp);
            image[i][j] = temp;
        }
    }
    fclose(fp);

    // Flip image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }

    // Flip image vertically
    for (i = 0; i < HEIGHT/2; i++) {
        for (j = 0; j < WIDTH; j++) {
            temp = image[i][j];
            image[i][j] = image[HEIGHT-i-1][j];
            image[HEIGHT-i-1][j] = temp;
        }
    }

    // Change brightness
    scale = 1.5;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (image[i][j] > 0 && image[i][j] < max_val) {
                new_image[i][j] = (int)round(image[i][j] * scale);
            } else {
                new_image[i][j] = image[i][j];
            }
        }
    }

    // Save new image to file
    fp = fopen("new_image.bmp", "wb");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            fwrite(&new_image[i][j], 1, 1, fp);
        }
    }
    fclose(fp);

    return 0;
}