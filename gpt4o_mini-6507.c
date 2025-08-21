//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct {
    unsigned char r, g, b; // Red, Green, Blue component
} Color;

typedef struct {
    Color pixels[HEIGHT][WIDTH];
} PixelArt;

void initializePalette(Color palette[]) {
    // Simple Color Palette
    palette[0] = (Color){ 0, 0, 0 };    // Black
    palette[1] = (Color){ 255, 255, 255 }; // White
    palette[2] = (Color){ 255, 0, 0 };  // Red
    palette[3] = (Color){ 0, 255, 0 };  // Green
    palette[4] = (Color){ 0, 0, 255 };  // Blue
    palette[5] = (Color){ 255, 255, 0 }; // Yellow
    palette[6] = (Color){ 0, 255, 255 }; // Cyan
    palette[7] = (Color){ 255, 0, 255 }; // Magenta
}

void initializePixelArt(PixelArt *art, Color palette[]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art->pixels[y][x] = palette[rand() % 8]; // Assign random color from palette
        }
    }
}

void savePixelArtToPPM(PixelArt *art, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    // Write header for PPM file
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fwrite(&art->pixels[y][x], sizeof(Color), 1, file);
        }
    }
    fclose(file);
    printf("Pixel art saved to %s\n", filename);
}

void displayPixelArt(PixelArt *art) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color p = art->pixels[y][x];
            // Using ASCII art representation for visualization
            if (p.r == 255 && p.g == 255 && p.b == 255) {
                putchar(' '); // White pixel
            } else if (p.r == 0 && p.g == 0 && p.b == 0) {
                printf("█"); // Black pixel
            } else if (p.r == 255 && p.g == 0 && p.b == 0) {
                printf("R"); // Red pixel
            } else if (p.r == 0 && p.g == 255 && p.b == 0) {
                printf("G"); // Green pixel
            } else if (p.r == 0 && p.g == 0 && p.b == 255) {
                printf("B"); // Blue pixel
            } else {
                printf("."); // Any other color
            }
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    Color palette[8];
    PixelArt art;

    initializePalette(palette);
    initializePixelArt(&art, palette);
    
    printf("Generated Pixel Art:\n");
    displayPixelArt(&art);
    
    savePixelArtToPPM(&art, "pixel_art.ppm");
    
    printf("Press enter to exit...");
    getchar();
    return 0;
}