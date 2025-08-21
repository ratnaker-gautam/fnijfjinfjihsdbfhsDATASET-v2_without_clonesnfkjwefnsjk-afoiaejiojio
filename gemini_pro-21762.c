//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random color
int random_color() {
    return random_range(0, 255);
}

// Function to set the background color of the console
void set_background_color(int r, int g, int b) {
    printf("\033[48;2;%d;%d;%dm", r, g, b);
}

// Function to set the text color of the console
void set_text_color(int r, int g, int b) {
    printf("\033[38;2;%d;%d;%dm", r, g, b);
}

// Function to reset the console colors to default
void reset_colors() {
    printf("\033[0m");
}

// Function to draw a single Fibonacci number
void draw_fibonacci(int n) {
    // Set the background color to a random color
    set_background_color(random_color(), random_color(), random_color());

    // Set the text color to white
    set_text_color(255, 255, 255);

    // Print the Fibonacci number
    printf("%d", n);

    // Reset the console colors to default
    reset_colors();
}

// Function to draw the Fibonacci sequence
void draw_fibonacci_sequence(int n) {
    // Iterate over the Fibonacci sequence from 0 to n
    for (int i = 0; i <= n; i++) {
        // Draw the Fibonacci number
        draw_fibonacci(i);

        // Print a space
        printf(" ");
    }

    // Print a newline
    printf("\n");
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Draw the Fibonacci sequence
    draw_fibonacci_sequence(100);

    return 0;
}