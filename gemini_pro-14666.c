//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the pixel art canvas
#define WIDTH 256
#define HEIGHT 256
unsigned char canvas[WIDTH][HEIGHT][3];

// Define the color palette
unsigned char palette[][3] = {
    {0, 0, 0}, // Black
    {255, 255, 255}, // White
    {255, 0, 0}, // Red
    {0, 255, 0}, // Green
    {0, 0, 255}, // Blue
    {255, 255, 0}, // Yellow
    {0, 255, 255}, // Cyan
    {255, 0, 255}, // Magenta
};

// Define the pixel art shapes
typedef struct {
    int x;
    int y;
    int width;
    int height;
    unsigned char color[3];
} Shape;

Shape shapes[] = {
    // Background
    {0, 0, WIDTH, HEIGHT, {0, 0, 0}},
    // Sun
    {50, 50, 100, 100, {255, 255, 0}},
    // Clouds
    {{25, 50}, {25, 50}, {50, 50}, {50, 50}, {0, 255, 255}},
    {{125, 150}, {125, 150}, {50, 50}, {50, 50}, {0, 255, 255}},
    {{225, 250}, {225, 250}, {50, 50}, {50, 50}, {0, 255, 255}},
    // House
    {{100, 150}, {100, 150}, {100, 100}, {100, 100}, {255, 0, 0}},
    {{100, 250}, {100, 250}, {100, 100}, {100, 100}, {0, 0, 0}},
    {{150, 150}, {150, 150}, {50, 100}, {50, 100}, {0, 255, 0}},
    {{150, 200}, {150, 200}, {50, 50}, {50, 50}, {0, 255, 0}},
    // Flowers
    {{25, 200}, {25, 200}, {25, 25}, {25, 25}, {255, 0, 0}},
    {{75, 200}, {75, 200}, {25, 25}, {25, 25}, {255, 0, 0}},
    {{125, 200}, {125, 200}, {25, 25}, {25, 25}, {255, 0, 0}},
    {{175, 200}, {175, 200}, {25, 25}, {25, 25}, {255, 0, 0}},
    {{225, 200}, {225, 200}, {25, 25}, {25, 25}, {255, 0, 0}},
};

// Draw a pixel art shape
void drawShape(Shape shape) {
    for (int x = shape.x; x < shape.x + shape.width; x++) {
        for (int y = shape.y; y < shape.y + shape.height; y++) {
            canvas[x][y][0] = shape.color[0];
            canvas[x][y][1] = shape.color[1];
            canvas[x][y][2] = shape.color[2];
        }
    }
}

// Generate the pixel art
void generatePixelArt() {
    // Draw the shapes
    for (int i = 0; i < sizeof(shapes) / sizeof(Shape); i++) {
        drawShape(shapes[i]);
    }

    // Save the pixel art to a file
    FILE *file = fopen("pixel_art.ppm", "wb");
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(canvas, sizeof(unsigned char), WIDTH * HEIGHT * 3, file);
    fclose(file);
}

// Main function
int main() {
    // Generate the pixel art
    generatePixelArt();

    return 0;
}