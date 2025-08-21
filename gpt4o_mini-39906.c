//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16
#define MAX_COLORS 16

typedef struct {
    char character;
    int color;
} Pixel;

Pixel canvas[HEIGHT][WIDTH];

const char* colors[MAX_COLORS] = {
    "\033[0;30m", "\033[0;31m", "\033[0;32m", "\033[0;33m",
    "\033[0;34m", "\033[0;35m", "\033[0;36m", "\033[0;37m",
    "\033[1;30m", "\033[1;31m", "\033[1;32m", "\033[1;33m",
    "\033[1;34m", "\033[1;35m", "\033[1;36m", "\033[1;37m"
};

void initialize_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x].character = ' ';
            canvas[y][x].color = 0; // Default to black
        }
    }
}

void set_pixel(int x, int y, char character, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].character = character;
        canvas[y][x].color = color % MAX_COLORS; // Ensure valid color index
    }
}

void draw_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%s%c", colors[canvas[y][x].color], canvas[y][x].character);
        }
        printf("\033[0m\n"); // Reset color
    }
}

void draw_square(int startX, int startY, int size, int color) {
    for (int y = startY; y < startY + size; y++) {
        for (int x = startX; x < startX + size; x++) {
            set_pixel(x, y, '#', color);
        }
    }
}

void draw_circle(int centerX, int centerY, int radius, int color) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int distance = (int)sqrt((centerX - x) * (centerX - x) + (centerY - y) * (centerY - y));
            if (distance == radius) {
                set_pixel(x, y, '*', color);
            }
        }
    }
}

void generate_random_art() {
    srand(time(NULL)); // Seed random number generator
    for (int i = 0; i < 10; i++) {
        int shape = rand() % 2; // 0 for square, 1 for circle
        int color = rand() % MAX_COLORS;
        int sizeOrRadius = rand() % 5 + 1;

        if (shape == 0) {
            int startX = rand() % (WIDTH - sizeOrRadius);
            int startY = rand() % (HEIGHT - sizeOrRadius);
            draw_square(startX, startY, sizeOrRadius, color);
        } else {
            int centerX = rand() % WIDTH;
            int centerY = rand() % HEIGHT;
            draw_circle(centerX, centerY, sizeOrRadius, color);
        }
    }
}

int main() {
    initialize_canvas();
    generate_random_art();
    draw_canvas();
    printf("\033[0m"); // Reset terminal color
    return 0;
}