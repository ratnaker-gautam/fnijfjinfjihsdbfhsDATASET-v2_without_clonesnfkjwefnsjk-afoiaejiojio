//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
// C Pixel Art Generator in a Shape Shifting Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Function to generate a random color
int random_color() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return (r << 16) | (g << 8) | b;
}

// Function to print a pixel
void print_pixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[2J");
}

// Function to generate a shape
void generate_shape(int x, int y, int size, int color) {
    int half_size = size / 2;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int distance = sqrt(pow(i - half_size, 2) + pow(j - half_size, 2));
            if (distance <= half_size) {
                print_pixel(x + i, y + j, color);
            }
        }
    }
}

// Function to generate a random shape
void generate_random_shape(int x, int y, int size) {
    int color = random_color();
    generate_shape(x, y, size, color);
}

// Function to generate a row of random shapes
void generate_row(int y) {
    int size = rand() % 6 + 4;
    int x = rand() % WIDTH;
    generate_random_shape(x, y, size);
}

// Function to generate a column of random shapes
void generate_column(int x) {
    int size = rand() % 6 + 4;
    int y = rand() % HEIGHT;
    generate_random_shape(x, y, size);
}

// Function to generate a random pixel art
void generate_art() {
    srand(time(NULL));
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                generate_row(i);
            } else {
                generate_column(j);
            }
        }
    }
}

// Main function
int main() {
    generate_art();
    return 0;
}
// End of C Pixel Art Generator in a Shape Shifting Style