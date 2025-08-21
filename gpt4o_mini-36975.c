//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH  80
#define HEIGHT 24

// Function to clear the console
void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}

// Function to plot a pixel on the "screen"
void plot(int x, int y) {
    // Normalize position to simulate a grid
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        printf("\033[%d;%dH*", y + 1, x + 1); // Move cursor and print "*"
    }
}

void draw_branch(int x, int y, double angle, double length, int depth) {
    if (depth == 0) return; // Stop recursion if depth is zero

    // Calculate the end point of the branch
    int new_x = x + (int)(length * cos(angle));
    int new_y = y - (int)(length * sin(angle));

    // Draw the branch
    plot(x, y);
    plot(new_x, new_y);

    // Move recursively to draw smaller branches
    draw_branch(new_x, new_y, angle - 0.5, length * 0.7, depth - 1); // Left branch
    draw_branch(new_x, new_y, angle + 0.5, length * 0.7, depth - 1); // Right branch
}

int main() {
    clear_screen();

    int start_x = WIDTH / 2;
    int start_y = HEIGHT - 1; // Starting from the bottom of the console

    printf("Let's grow a cheerful fractal tree!\n");
    sleep(2); // Pause for effect

    // Draw the fractal tree starting from the bottom center
    draw_branch(start_x, start_y, -M_PI / 2, 10, 7); // Starting angle -90 degrees

    // Let the tree stay for a moment, then clear the screen
    sleep(5);
    clear_screen();

    printf("Thank you for watching our whimsical tree grow!\n");
    return 0;
}