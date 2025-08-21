//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR_VALUE 255

typedef struct {
    uint8_t r, g, b;
} Pixel;

// Function prototypes
void flip_image_horizontally(Pixel image[HEIGHT][WIDTH]);
void change_brightness(Pixel image[HEIGHT][WIDTH], int value);
void change_contrast(Pixel image[HEIGHT][WIDTH], float factor);
void save_image(const char *filename, Pixel image[HEIGHT][WIDTH]);

int main() {
    Pixel image[HEIGHT][WIDTH];

    // Initialize a simple gradient image for demonstration
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = (x * MAX_COLOR_VALUE) / WIDTH; // Gradient for Red
            image[y][x].g = (y * MAX_COLOR_VALUE) / HEIGHT; // Gradient for Green
            image[y][x].b = 50; // Static Blue value
        }
    }

    // Save original image
    save_image("original_image.ppm", image);
    
    // Flip the image horizontally
    flip_image_horizontally(image);
    save_image("flipped_image.ppm", image);

    // Reset for brightness change
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = (x * MAX_COLOR_VALUE) / WIDTH;
            image[y][x].g = (y * MAX_COLOR_VALUE) / HEIGHT;
            image[y][x].b = 50;
        }
    }
    change_brightness(image, 50); // Increase brightness
    save_image("brightness_changed_image.ppm", image);
    
    // Reset for contrast change
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = (x * MAX_COLOR_VALUE) / WIDTH;
            image[y][x].g = (y * MAX_COLOR_VALUE) / HEIGHT;
            image[y][x].b = 50;
        }
    }
    change_contrast(image, 2.0); // Increase contrast
    save_image("contrast_changed_image.ppm", image);

    return 0;
}

// Function to flip the image horizontally
void flip_image_horizontally(Pixel image[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH / 2; x++) {
            Pixel temp = image[y][x];
            image[y][x] = image[y][WIDTH - 1 - x];
            image[y][WIDTH - 1 - x] = temp;
        }
    }
}

// Function to change the brightness of the image
void change_brightness(Pixel image[HEIGHT][WIDTH], int value) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = (image[y][x].r + value > MAX_COLOR_VALUE) ? 
                            MAX_COLOR_VALUE : (image[y][x].r + value < 0) ? 
                            0 : image[y][x].r + value;

            image[y][x].g = (image[y][x].g + value > MAX_COLOR_VALUE) ? 
                            MAX_COLOR_VALUE : (image[y][x].g + value < 0) ? 
                            0 : image[y][x].g + value;

            image[y][x].b = (image[y][x].b + value > MAX_COLOR_VALUE) ? 
                            MAX_COLOR_VALUE : (image[y][x].b + value < 0) ? 
                            0 : image[y][x].b + value;
        }
    }
}

// Function to change the contrast of the image
void change_contrast(Pixel image[HEIGHT][WIDTH], float factor) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = (image[y][x].r - MAX_COLOR_VALUE / 2) * factor + MAX_COLOR_VALUE / 2;
            image[y][x].g = (image[y][x].g - MAX_COLOR_VALUE / 2) * factor + MAX_COLOR_VALUE / 2;
            image[y][x].b = (image[y][x].b - MAX_COLOR_VALUE / 2) * factor + MAX_COLOR_VALUE / 2;

            // Clamp to [0, MAX_COLOR_VALUE]
            image[y][x].r = (image[y][x].r < 0) ? 0 : (image[y][x].r > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : image[y][x].r);
            image[y][x].g = (image[y][x].g < 0) ? 0 : (image[y][x].g > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : image[y][x].g);
            image[y][x].b = (image[y][x].b < 0) ? 0 : (image[y][x].b > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : image[y][x].b);
        }
    }
}

// Function to save the image in PPM format
void save_image(const char *filename, Pixel image[HEIGHT][WIDTH]) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Failed to open file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Write PPM header
    fprintf(fp, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR_VALUE);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", image[y][x].r, image[y][x].g, image[y][x].b);
        }
        fprintf(fp, "\n");
    }
    
    fclose(fp);
    printf("Saved image: %s\n", filename);
}