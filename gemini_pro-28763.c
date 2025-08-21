//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the pixel art canvas
#define WIDTH 256
#define HEIGHT 256
#define MAX_COLORS 256

// Define the pixel art colors
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

Color colors[MAX_COLORS];

// Define the pixel art image
unsigned char image[WIDTH][HEIGHT];

// Initialize the pixel art canvas with a white background
void init_canvas() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image[x][y] = 255;
        }
    }
}

// Draw a line from (x0, y0) to (x1, y1) with the specified color index
void draw_line(int x0, int y0, int x1, int y1, int color_index) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    
    int err = dx - dy;
    
    while (true) {
        image[x0][y0] = color_index;
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx) { err += dx; y0 += sy; }
    }
}

// Draw a filled rectangle from (x0, y0) to (x1, y1) with the specified color index
void draw_filled_rectangle(int x0, int y0, int x1, int y1, int color_index) {
    for (int x = x0; x <= x1; x++) {
        for (int y = y0; y <= y1; y++) {
            image[x][y] = color_index;
        }
    }
}

// Draw a circle with the specified center (x0, y0) and radius with the specified color index
void draw_circle(int x0, int y0, int radius, int color_index) {
    int x = radius;
    int y = 0;
    int err = 0;
    
    while (x >= y) {
        image[x0 + x][y0 + y] = color_index;
        image[x0 - x][y0 + y] = color_index;
        image[x0 + x][y0 - y] = color_index;
        image[x0 - x][y0 - y] = color_index;
        image[x0 + y][y0 + x] = color_index;
        image[x0 - y][y0 + x] = color_index;
        image[x0 + y][y0 - x] = color_index;
        image[x0 - y][y0 - x] = color_index;
    
        if (err <= 0) {
            y++;
            err += 2*y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2*x + 1;
        }
    }
}

// Draw a filled circle with the specified center (x0, y0) and radius with the specified color index
void draw_filled_circle(int x0, int y0, int radius, int color_index) {
    int x = radius;
    int y = 0;
    int err = 0;
    
    while (x >= y) {
        for (int i = x0 - x; i <= x0 + x; i++) {
            image[i][y0 + y] = color_index;
            image[i][y0 - y] = color_index;
        }
        for (int i = x0 - y; i <= x0 + y; i++) {
            image[i][y0 + x] = color_index;
            image[i][y0 - x] = color_index;
        }
    
        if (err <= 0) {
            y++;
            err += 2*y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2*x + 1;
        }
    }
}

// Save the pixel art image to a PPM file
void save_image(char *filename) {
    FILE *file = fopen(filename, "w");
    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(file, "%d %d %d ", colors[image[x][y]].r, colors[image[x][y]].g, colors[image[x][y]].b);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

// Generate a random color palette
void generate_palette() {
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

// Draw a random pixel art image
void draw_random_image() {
    for (int i = 0; i < 1000; i++) {
        int x0 = rand() % WIDTH;
        int y0 = rand() % HEIGHT;
        int x1 = rand() % WIDTH;
        int y1 = rand() % HEIGHT;
        int color_index = rand() % MAX_COLORS;
        int shape = rand() % 4;
        
        switch (shape) {
            case 0:
                draw_line(x0, y0, x1, y1, color_index);
                break;
            case 1:
                draw_filled_rectangle(x0, y0, x1, y1, color_index);
                break;
            case 2:
                draw_circle(x0, y0, rand() % 100, color_index);
                break;
            case 3:
                draw_filled_circle(x0, y0, rand() % 100, color_index);
                break;
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Initialize the pixel art canvas
    init_canvas();
    
    // Generate a random color palette
    generate_palette();
    
    // Draw a random pixel art image
    draw_random_image();
    
    // Save the pixel art image to a PPM file
    save_image("pixel_art.ppm");
    
    return 0;
}