//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Define pixel colors
#define CLEAR   ' '  // Represent clear pixels
#define BLOCK   '#'  // Represents filled pixels

// Function to initialize the canvas
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = CLEAR;
        }
    }
}

// Function to display the pixel art
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal for better view
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Draw a square on the canvas
void draw_square(char canvas[HEIGHT][WIDTH], int x, int y, int size) {
    for (int i = y; i < y + size && i < HEIGHT; i++) {
        for (int j = x; j < x + size && j < WIDTH; j++) {
            canvas[i][j] = BLOCK;
        }
    }
}

// Draw a line on the canvas
void draw_line(char canvas[HEIGHT][WIDTH], int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);

    float x_inc = (float)dx / (float)steps;
    float y_inc = (float)dy / (float)steps;
    float x = x0;
    float y = y0;

    for (int i = 0; i <= steps; i++) {
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            canvas[(int)y][(int)x] = BLOCK;
        }
        x += x_inc;
        y += y_inc;
    }
}

// Draw a filled rectangle
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height) {
    for (int i = y; i < y + height && i < HEIGHT; i++) {
        for (int j = x; j < x + width && j < WIDTH; j++) {
            canvas[i][j] = BLOCK;
        }
    }
}

// Function to fill the canvas with a pattern
void fill_pattern(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if ((i + j) % 2 == 0) {
                canvas[i][j] = BLOCK;
            }
        }
    }
}

// Animation to draw pixel art
void animate_art() {
    char canvas[HEIGHT][WIDTH];
    initialize_canvas(canvas);
    
    // Simple animation loop
    for (int i = 0; i < 20; i++) {
        initialize_canvas(canvas);
        draw_square(canvas, 5, 5, 5);
        draw_line(canvas, 0, 0, 39, 19);
        display_canvas(canvas);
        usleep(300000); // Sleep for 300 milliseconds
    }
    
    // Show the final pattern
    initialize_canvas(canvas);
    fill_pattern(canvas);
    display_canvas(canvas);
    usleep(1000000); // Pause for a second before exit
}

int main() {
    printf("Welcome to the Pixel Art Generator!\n");
    printf("Let's create some awesome pixel art.\n");
    animate_art();
   
    printf("\nThanks for watching!\n");
    return 0;
}