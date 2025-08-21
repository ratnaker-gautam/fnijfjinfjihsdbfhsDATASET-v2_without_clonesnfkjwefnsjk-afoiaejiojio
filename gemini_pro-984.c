//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Pixel art canvas dimensions
#define CANVAS_WIDTH 100
#define CANVAS_HEIGHT 100

// RGB color values
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

// Pixel art canvas
Color canvas[CANVAS_WIDTH][CANVAS_HEIGHT];

// Function to set a pixel on the canvas
void setPixel(int x, int y, Color color) {
    if (x >= 0 && x < CANVAS_WIDTH && y >= 0 && y < CANVAS_HEIGHT) {
        canvas[x][y] = color;
    }
}

// Function to generate a random color
Color randomColor() {
    Color color;
    color.r = rand() % 256;
    color.g = rand() % 256;
    color.b = rand() % 256;
    return color;
}

// Function to generate pixel art
void generatePixelArt() {
    // Initialize the canvas with white pixels
    for (int i = 0; i < CANVAS_WIDTH; i++) {
        for (int j = 0; j < CANVAS_HEIGHT; j++) {
            canvas[i][j] = (Color) {255, 255, 255};
        }
    }

    // Generate random pixels
    for (int i = 0; i < CANVAS_WIDTH * CANVAS_HEIGHT; i++) {
        int x = rand() % CANVAS_WIDTH;
        int y = rand() % CANVAS_HEIGHT;
        Color color = randomColor();
        setPixel(x, y, color);
    }
}

// Function to print the pixel art canvas to a file
void printCanvasToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", CANVAS_WIDTH, CANVAS_HEIGHT);
    fprintf(file, "255\n");

    for (int i = 0; i < CANVAS_WIDTH; i++) {
        for (int j = 0; j < CANVAS_HEIGHT; j++) {
            fprintf(file, "%d %d %d ", canvas[i][j].r, canvas[i][j].g, canvas[i][j].b);
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate pixel art
    generatePixelArt();

    // Print the pixel art canvas to a file
    printCanvasToFile("pixel_art.ppm");

    return 0;
}