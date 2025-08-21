//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

// Define the color palette
int color_palette[MAX_COLORS] = {
    0x000000,    // Black
    0xFF0000,    // Red
    0x00FF00,    // Green
    0xFFFF00,    // Yellow
    0x0000FF,    // Blue
    0xFF00FF,    // Magenta
    0x00FFFF,    // Cyan
    0xFFFFFF,    // White
};

// Generate a random color
int rand_color() {
    return color_palette[rand() % MAX_COLORS];
}

// Generate a random pixel art image
void generate_art(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    // Initialize the image with a random background color
    int bg_color = rand_color();
    fputc(bg_color >> 16, fp);
    fputc(bg_color >> 8, fp);
    fputc(bg_color, fp);

    // Generate random pixels
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int color = rand_color();
            fputc(color >> 16, fp);
            fputc(color >> 8, fp);
            fputc(color, fp);
        }
    }

    fclose(fp);
}

// Main function
int main() {
    srand(time(NULL));

    char filename[100];
    sprintf(filename, "art_%d.bmp", rand());

    generate_art(filename);

    printf("Generated pixel art image: %s\n", filename);

    return 0;
}