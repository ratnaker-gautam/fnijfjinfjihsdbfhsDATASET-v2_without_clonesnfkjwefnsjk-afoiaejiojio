//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    printf("\033[2;%d;%d;%dm ", color, x, y);
}

// Function to clear the screen
void clear_screen() {
    printf("\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            draw_pixel(j, i, BLACK);
        }
    }
}

// Function to generate a random color
int random_color() {
    int color = rand() % 7;
    return color;
}

// Function to generate a random number within a range
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random shape
void random_shape(int x, int y) {
    int shape_type = rand() % 3; // 0 = circle, 1 = square, 2 = triangle

    switch (shape_type) {
        case 0: // Circle
            int radius = random_range(1, 5);
            for (int i = 0; i < 2 * radius; i++) {
                int distance = sqrt(pow(i - radius, 2) + pow(y - (HEIGHT / 2), 2));
                if (distance <= radius) {
                    draw_pixel(x + i, y + (HEIGHT / 2), random_color());
                }
            }
            break;
        case 1: // Square
            int side_length = random_range(1, 5);
            for (int i = 0; i < side_length; i++) {
                for (int j = 0; j < side_length; j++) {
                    draw_pixel(x + i, y + j, random_color());
                }
            }
            break;
        case 2: // Triangle
            int base = random_range(1, 5);
            for (int i = 0; i < base; i++) {
                draw_pixel(x + i, y + (HEIGHT / 2), random_color());
            }
            break;
    }
}

// Function to generate a random pixel art
void generate_pixel_art() {
    srand(time(NULL));
    clear_screen();

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            random_shape(i, j);
        }
    }
}

int main() {
    generate_pixel_art();
    return 0;
}