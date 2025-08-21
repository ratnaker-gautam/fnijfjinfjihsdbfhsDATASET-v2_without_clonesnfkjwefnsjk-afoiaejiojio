//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16
#define PIXEL_COUNT (WIDTH * HEIGHT)

// Define colors as RGB values
typedef struct {
    unsigned char r, g, b;
} Color;

// Define a simple pixel art structure
typedef struct {
    Color pixels[PIXEL_COUNT];
} PixelArt;

// Function to initialize pixel art with a grateful theme
void initGratefulArt(PixelArt *art) {
    for (int i = 0; i < PIXEL_COUNT; i++) {
        if (i % WIDTH < 5 && i / WIDTH < 5) {
            // Create a heart shape in RGB color
            art->pixels[i] = (Color) {255, 0, 0}; // Red
        } else if (i % WIDTH == 0 || i % WIDTH == WIDTH - 1 || i / WIDTH == 0 || i / WIDTH == HEIGHT - 1) {
            // Border in dark grey
            art->pixels[i] = (Color) {50, 50, 50}; // Dark Grey
        } else {
            // Fill the inside with white
            art->pixels[i] = (Color) {255, 255, 255}; // White
        }
    }
}

// Function to display pixel art in the terminal
void displayArt(PixelArt *art) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color pixel = art->pixels[y * WIDTH + x];
            printf("\033[48;2;%d;%d;%dm ", pixel.r, pixel.g, pixel.b);
        }
        printf("\033[0m\n");
    }
}

// Function to save pixel art to a PPM file
void saveToPPM(const char *filename, PixelArt *art) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't open file for writing.\n");
        return;
    }
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < PIXEL_COUNT; i++) {
        fwrite(&art->pixels[i], sizeof(Color), 1, file);
    }
    fclose(file);
    printf("Art saved to %s\n", filename);
}

// Generate a random pixel effect
void randomPixelEffect(PixelArt *art) {
    srand(time(NULL));
    for (int i = 0; i < PIXEL_COUNT; i++) {
        if (rand() % 10 < 2) { // 20% chance to change a pixel
            art->pixels[i] = (Color) {rand() % 256, rand() % 256, rand() % 256};
        }
    }
}

// Main function
int main() {
    PixelArt gratefulArt;
    
    initGratefulArt(&gratefulArt);
    printf("Here's a grateful pixel art representation:\n");
    displayArt(&gratefulArt);
    
    char filename[64];
    printf("Enter filename to save (without extension): ");
    scanf("%63s", filename);
    strcat(filename, ".ppm");

    saveToPPM(filename, &gratefulArt);
    
    // Optional: Apply a random pixel effect
    randomPixelEffect(&gratefulArt);
    printf("Art with random effects:\n");
    displayArt(&gratefulArt);

    return 0;
}