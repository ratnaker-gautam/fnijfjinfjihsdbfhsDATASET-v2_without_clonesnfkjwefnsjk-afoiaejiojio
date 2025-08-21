//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Image dimensions
#define WIDTH 640
#define HEIGHT 480

// Image data
unsigned char img[WIDTH * HEIGHT * 3];

// Main function
int main() {
    // Load image from file
    FILE *fp = fopen("image.jpg", "rb");
    if (fp == NULL) {
        printf("Error opening image file");
        return 1;
    }
    fread(img, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Create a new image
    unsigned char new_img[WIDTH * HEIGHT * 3];

    // Apply a grayscale filter
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int gray = (img[i * 3] + img[i * 3 + 1] + img[i * 3 + 2]) / 3;
        new_img[i * 3] = gray;
        new_img[i * 3 + 1] = gray;
        new_img[i * 3 + 2] = gray;
    }

    // Apply a blur filter
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;

        // Calculate the average color of the surrounding pixels
        int sum_r = 0, sum_g = 0, sum_b = 0;
        int count = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (x + j >= 0 && x + j < WIDTH && y + k >= 0 && y + k < HEIGHT) {
                    sum_r += new_img[(x + j) * 3 + (y + k) * WIDTH * 3];
                    sum_g += new_img[(x + j) * 3 + 1 + (y + k) * WIDTH * 3];
                    sum_b += new_img[(x + j) * 3 + 2 + (y + k) * WIDTH * 3];
                    count++;
                }
            }
        }

        // Set the new pixel color to the average color
        new_img[i * 3] = sum_r / count;
        new_img[i * 3 + 1] = sum_g / count;
        new_img[i * 3 + 2] = sum_b / count;
    }

    // Save the new image to a file
    fp = fopen("new_image.jpg", "wb");
    if (fp == NULL) {
        printf("Error saving image file");
        return 1;
    }
    fwrite(new_img, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Free memory
    free(img);
    free(new_img);

    return 0;
}