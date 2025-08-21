//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 40
#define HEIGHT 20

enum Pixel {
    EMPTY = ' ',
    PIXEL = '#'
};

void init_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = EMPTY;
        }
    }
}

void draw_pixel(char canvas[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL;
    }
}

void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h) {
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            draw_pixel(canvas, x + j, y + i);
        }
    }
}

void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int r) {
    for (int y = -r; y <= r; y++) {
        for (int x = -r; x <= r; x++) {
            if (x * x + y * y <= r * r) {
                draw_pixel(canvas, cx + x, cy + y);
            }
        }
    }
}

void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3) {
    // Draw a filled triangle using a simple scan-line fill algorithm
    for (int y = 0; y < HEIGHT; y++) {
        int minX = WIDTH, maxX = -1;
        
        // Find intersection points with the triangle edges
        int edges[3][2] = {{x1, y1}, {x2, y2}, {x3, y3}};
        for (int i = 0; i < 3; i++) {
            int xA = edges[i][0];
            int yA = edges[i][1];
            int xB = edges[(i + 1) % 3][0];
            int yB = edges[(i + 1) % 3][1];

            // Check for horizontal line segment
            if (yA == yB) continue;

            // Calculate intersection with current line
            int xIntersect = xA + (xB - xA) * (y - yA) / (yB - yA);
            if (yA < yB) {
                if (y >= yA && y < yB) {
                    if (xIntersect < minX) minX = xIntersect;
                    if (xIntersect > maxX) maxX = xIntersect;
                }
            } else {
                if (y >= yB && y < yA) {
                    if (xIntersect < minX) minX = xIntersect;
                    if (xIntersect > maxX) maxX = xIntersect;
                }
            }
        }

        // Fill the triangle's range in the y-th row
        for (int x = minX; x <= maxX; x++) {
            draw_pixel(canvas, x, y);
        }
    }
}

void print_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void clear_canvas(char canvas[HEIGHT][WIDTH]) {
    init_canvas(canvas);
}

int main() {
    char canvas[HEIGHT][WIDTH];
    clear_canvas(canvas);
    
    // Drawing different shapes
    draw_rectangle(canvas, 5, 2, 10, 4);
    draw_circle(canvas, 20, 10, 5);
    draw_triangle(canvas, 30, 5, 35, 15, 25, 15);

    // Print the generated pixel art
    print_canvas(canvas);
    
    return 0;
}