//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_SIZE 1000
#define MAX_COLOR 256

// Define the pixel struct
typedef struct {
    int x;
    int y;
    unsigned char color;
} Pixel;

// Define the image struct
typedef struct {
    int width;
    int height;
    Pixel *pixels;
} Image;

// Initialize the image with default values
Image init_image() {
    Image image = {0, 0, NULL};
    image.pixels = calloc(MAX_SIZE, sizeof(Pixel));
    return image;
}

// Set a pixel in the image
void set_pixel(Image *image, int x, int y, unsigned char color) {
    if (x >= 0 && x < image->width && y >= 0 && y < image->height) {
        image->pixels[y * image->width + x].color = color;
    }
}

// Get a pixel from the image
unsigned char get_pixel(Image *image, int x, int y) {
    if (x >= 0 && x < image->width && y >= 0 && y < image->height) {
        return image->pixels[y * image->width + x].color;
    } else {
        return 0;
    }
}

// Print the image to the console
void print_image(Image *image) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            printf("%d ", get_pixel(image, j, i));
        }
        printf("\n");
    }
}

// Main function
int main() {
    Image image = init_image();
    int choice;
    while (true) {
        printf("1. Set pixel\n2. Get pixel\n3. Print image\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int x, y, color;
                printf("Enter x: ");
                scanf("%d", &x);
                printf("Enter y: ");
                scanf("%d", &y);
                printf("Enter color: ");
                scanf("%d", &color);
                set_pixel(&image, x, y, color);
                break;
            case 2:
                int px, py;
                printf("Enter x: ");
                scanf("%d", &px);
                printf("Enter y: ");
                scanf("%d", &py);
                unsigned char c = get_pixel(&image, px, py);
                printf("Color: %d\n", c);
                break;
            case 3:
                print_image(&image);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}