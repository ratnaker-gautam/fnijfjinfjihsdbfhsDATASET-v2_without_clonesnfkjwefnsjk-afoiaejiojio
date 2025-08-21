//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void draw_pixel(int x, int y, char pixel) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return; // Out of bounds
    printf("\033[%d;%dH%c", y+1, x+1, pixel); // Move cursor and print pixel
}

void draw_shape() {
    // Drawing a house with a triangle roof and a rectangular base
    char house_base = '#';
    char roof = '^';

    // Draw roof
    for (int i = 0; i < 10; i++) {
        draw_pixel(15 - i / 2, 5 - i, roof);
        draw_pixel(15 + i / 2, 5 - i, roof);
    }

    // Draw base
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 8; j++) {
            draw_pixel(11 + j, 5 + i, house_base);
        }
    }
}

void draw_window(int x, int y) {
    char window_char = 'O';
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            draw_pixel(x + j, y + i, window_char);
        }
    }
}

void draw_door() {
    char door_char = 'D';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {
            draw_pixel(13 + j, 9 + i, door_char);
        }
    }
}

void draw_tree() {
    char tree_trunk = '|';
    char tree_leaves = '*';

    // Draw trunk
    draw_pixel(32, 11, tree_trunk);
    draw_pixel(32, 12, tree_trunk);

    // Draw leaves
    for (int i = 0; i < 3; i++) {
        draw_pixel(30 + i, 10 - i, tree_leaves);
        draw_pixel(30 + i, 10 + i, tree_leaves);
        draw_pixel(32 - i, 10 - i, tree_leaves);
        draw_pixel(32 - i, 10 + i, tree_leaves);
    }
}

void draw_sky() {
    for (int i = 0; i < WIDTH; i++) {
        draw_pixel(i, 0, '-'); // Draw sky
    }
}

void draw_ground() {
    for (int i = 0; i < WIDTH; i++) {
        draw_pixel(i, HEIGHT - 1, '=');
    }
}

int main() {
    clear_screen();

    draw_sky();           // Draw the sky above
    draw_shape();        // Draw the house
    draw_window(12, 6);  // Draw windows
    draw_door();         // Draw a door
    draw_tree();         // Draw a tree
    draw_ground();       // Draw the ground below

    // Display the complete scene
    printf("\nPress enter to exit...");
    getchar(); // Wait for user input

    return 0;
}