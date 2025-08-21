//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 32
#define HEIGHT 16

typedef struct {
    uint8_t r, g, b;
} Color;

Color palette[16];

void init_palette() {
    palette[0] = (Color){0, 0, 0};       // Black
    palette[1] = (Color){255, 0, 0};     // Red
    palette[2] = (Color){0, 255, 0};     // Green
    palette[3] = (Color){0, 0, 255};     // Blue
    palette[4] = (Color){255, 255, 0};   // Yellow
    palette[5] = (Color){0, 255, 255};   // Cyan
    palette[6] = (Color){255, 0, 255};   // Magenta
    palette[7] = (Color){192, 192, 192}; // Light Gray
    palette[8] = (Color){128, 128, 128}; // Dark Gray
    palette[9] = (Color){255, 165, 0};   // Orange
    palette[10] = (Color){75, 0, 130};   // Indigo
    palette[11] = (Color){255, 20, 147}; // Deep Pink
    palette[12] = (Color){0, 128, 128};  // Teal
    palette[13] = (Color){255, 69, 0};   // Red-Orange
    palette[14] = (Color){160, 32, 240};  // Purple
    palette[15] = (Color){255, 255, 255}; // White
}

void render_pixel(int x, int y, Color color) {
    printf("\033[%d;%dH\033[48;2;%d;%d;%dm ", y+1, x+1, color.r, color.g, color.b);
    fflush(stdout);
}

void clear_screen() {
    printf("\033[2J");
    printf("\033[0;0H");
    fflush(stdout);
}

void randomize_pixel_pattern() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % 16;
            render_pixel(x, y, palette[color_index]);
        }
    }
}

void draw_mandelbrot() {
    int max_iter = 100;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 0, zy = 0, cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iter = 0;

            while (zx * zx + zy * zy < 4 && iter < max_iter) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;
                iter++;
            }

            int color_index = (double)iter / max_iter * 15;
            render_pixel(x, y, palette[color_index]);
        }
    }
}

int main() {
    srand(time(NULL));
    init_palette();

    clear_screen();

    for (int i = 0; i < 50; i++) {
        clear_screen();
        randomize_pixel_pattern();
        usleep(200000);
    }

    clear_screen();
    draw_mandelbrot();

    // Reset terminal color
    printf("\033[0m");
    printf("\033[0;0HPress ENTER to exit.\n");
    getchar(); // Wait for user input before exiting

    return 0;
}