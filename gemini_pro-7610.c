//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: artistic
#include <stdio.h>
#include <math.h>

int main() {
    // Define the canvas size
    int width = 800;
    int height = 600;

    // Create the canvas
    char canvas[height][width];

    // Fill the canvas with white
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Draw a circle
    int radius = 100;
    int center_x = width / 2;
    int center_y = height / 2;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (sqrt(pow(x - center_x, 2) + pow(y - center_y, 2)) < radius) {
                canvas[y][x] = '*';
            }
        }
    }

    // Draw a line
    int start_x = 100;
    int start_y = 100;
    int end_x = 700;
    int end_y = 500;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x == start_x + (y - start_y) * (end_x - start_x) / (end_y - start_y)) {
                canvas[y][x] = '-';
            }
        }
    }

    // Draw a triangle
    int triangle_points[3][2] = {{100, 100}, {700, 100}, {400, 500}};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x >= triangle_points[0][0] && x <= triangle_points[1][0] && y >= triangle_points[0][1] && y <= triangle_points[2][1]) {
                canvas[y][x] = '/';
            }
            if (x >= triangle_points[1][0] && x <= triangle_points[2][0] && y >= triangle_points[1][1] && y <= triangle_points[2][1]) {
                canvas[y][x] = '\\';
            }
            if (x >= triangle_points[0][0] && x <= triangle_points[2][0] && y >= triangle_points[0][1] && y <= triangle_points[1][1]) {
                canvas[y][x] = '-';
            }
        }
    }

    // Print the canvas
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }

    return 0;
}