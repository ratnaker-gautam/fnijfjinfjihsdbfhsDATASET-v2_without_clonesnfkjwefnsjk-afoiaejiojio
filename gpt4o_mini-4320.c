//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

void print_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

void invert_image(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = 255 - image[i][j];
        }
    }
}

void grayscale_image(int image[HEIGHT][WIDTH]) {
    // Simple simulation for grayscale since the image is already "grayscale."
    // Usually, this would involve averaging R, G, B values for colored images.
    // Here, we retain the same values.
}

void blur_image(int image[HEIGHT][WIDTH]) {
    int temp[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int sum = 0, count = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    int new_i = i + x;
                    int new_j = j + y;
                    if (new_i >= 0 && new_i < HEIGHT && new_j >= 0 && new_j < WIDTH) {
                        sum += image[new_i][new_j];
                        count++;
                    }
                }
            }
            temp[i][j] = sum / count;
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = temp[i][j];
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH] = {
        {  0,  40,  80, 120, 160 },
        { 20,  60, 100, 140, 200 },
        { 30, 100, 150, 180, 220 },
        {  5,  55,  75,  95, 130 },
        { 10,  30,  50,  70,  90 }
    };

    printf("Original Image:\n");
    print_image(image);
    
    printf("\nInverted Image:\n");
    invert_image(image);
    print_image(image);
    
    printf("\nGrayscale Image:\n");
    grayscale_image(image);
    print_image(image);
    
    printf("\nBlurred Image:\n");
    blur_image(image);
    print_image(image);

    return 0;
}