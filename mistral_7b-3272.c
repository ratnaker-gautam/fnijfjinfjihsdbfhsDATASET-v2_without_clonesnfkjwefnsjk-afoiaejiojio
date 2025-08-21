//MISTRAL-7B DATASET v1.0 Category: Image Editor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 21
#define HEIGHT 11

void print_image(int image[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[j][i]);
        }
        printf("\n");
    }
}

void set_pixel(int image[WIDTH][HEIGHT], int x, int y, int value) {
    image[x][y] = value;
}

int main() {
    int image[WIDTH][HEIGHT];
    int x, y, value;

    // Initialize image with zeros
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[j][i] = 0;
        }
    }

    // Load image from user input
    printf("Enter image dimensions (width and height): ");
    scanf("%d%d", &x, &y);
    if (x > WIDTH || y > HEIGHT) {
        printf("Error: dimensions too large.\n");
        return 1;
    }

    printf("Enter pixel values (comma-separated): ");
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++) {
            scanf("%d,%d", &value, &value);
            set_pixel(image, j, i, value);
        }
    }

    // Print loaded image
    printf("Loaded image:\n");
    print_image(image);

    // Edit image
    printf("Edit image (set pixel value): x y value\n");
    while (1) {
        scanf("%d%d%d", &x, &y, &value);
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            printf("Error: out of bounds.\n");
            continue;
        }
        set_pixel(image, x, y, value);
    }

    return 0;
}