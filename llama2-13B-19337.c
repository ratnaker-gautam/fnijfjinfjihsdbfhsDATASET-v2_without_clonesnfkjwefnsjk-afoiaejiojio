//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define a struct to represent a pixel on the screen
typedef struct pixel {
    char color; // either ' ' or '#'
    int x; // coordinate of the pixel
    int y; // coordinate of the pixel
} Pixel;

// Define an array to store the pixels of the screen
Pixel screen[WIDTH][HEIGHT];

// Function to set a pixel to a given color
void set_pixel(int x, int y, char color) {
    screen[x][y].color = color;
}

// Function to print the screen
void print_screen() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (screen[i][j].color == ' ') {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

// Function to draw a line on the screen
void draw_line(int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) {
        set_pixel(i, y1, '#');
    }
    for (int i = y1; i <= y2; i++) {
        set_pixel(x1, i, '#');
    }
}

// Function to draw a peace sign on the screen
void draw_peace_sign() {
    draw_line(0, 0, WIDTH / 2, HEIGHT / 2);
    draw_line(WIDTH / 2, 0, WIDTH / 2, HEIGHT);
    draw_line(WIDTH / 2, HEIGHT, 0, HEIGHT / 2);
    draw_line(0, HEIGHT / 2, WIDTH, HEIGHT / 2);
}

int main() {
    // Initialize the screen with spaces
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            screen[i][j].color = ' ';
        }
    }

    // Draw the peace sign on the screen
    draw_peace_sign();

    // Print the screen
    print_screen();

    return 0;
}