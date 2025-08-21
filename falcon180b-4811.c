//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 5
#define NUM_COLORS 16

// Function to generate a random color
int random_color() {
    return rand() % NUM_COLORS;
}

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    printf("\033[2;%d;%d;%dm ", 0, color, 0);
    printf("\033[2A"); // Move cursor up
}

// Function to clear the screen
void clear_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            draw_pixel(j, i, 0);
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize screen
    clear_screen();

    // Draw a circle
    int x = WIDTH / 2 - 10;
    int y = HEIGHT / 2 - 10;
    int color = random_color();
    for (int i = 0; i < 20; i++) {
        int radius = i * PIXEL_SIZE;
        for (int j = 0; j < 20; j++) {
            int distance = sqrt(pow(radius - 10, 2) + pow(j - 10, 2));
            if (distance <= radius * 0.8) {
                draw_pixel(x + i, y + j, color);
            }
        }
    }

    // Draw a rectangle
    x = 10;
    y = 10;
    color = random_color();
    for (int i = 0; i < 30; i++) {
        for (int j = 0; j < 20; j++) {
            draw_pixel(x + i, y + j, color);
        }
    }

    // Draw a triangle
    x = WIDTH - 30;
    y = HEIGHT - 30;
    color = random_color();
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            int distance = sqrt(pow(20 - i, 2) + pow(j - 10, 2));
            if (distance <= 20 * 0.8) {
                draw_pixel(x - i, y - j, color);
            }
        }
    }

    return 0;
}