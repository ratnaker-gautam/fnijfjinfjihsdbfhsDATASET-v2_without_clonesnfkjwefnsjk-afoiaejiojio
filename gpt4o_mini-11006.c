//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define EMPTY '.'
#define FILLED '#'

// Function to initialize the canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY;
        }
    }
}

// Function to display the canvas on the terminal
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    system("clear"); // Clears the terminal for a clean display
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to set a pixel on the canvas to filled
void setPixel(char canvas[HEIGHT][WIDTH], int x, int y) {
    if(x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = FILLED;
    }
}

// Function to create a simple animated scene like a bouncing ball
void animateCanvas() {
    char canvas[HEIGHT][WIDTH];
    int x = WIDTH / 2, y = HEIGHT / 2; // Start in the middle
    int dx = 1, dy = 1; // Change in direction
    
    for(int steps = 0; steps < 100; steps++) {
        initializeCanvas(canvas);
        setPixel(canvas, x, y);
        displayCanvas(canvas);
        usleep(100000); // Sleep for 100 milliseconds

        // Update the position
        x += dx;
        y += dy;

        // Bounce off the walls
        if(x <= 0 || x >= WIDTH - 1) {
            dx = -dx; // Change horizontal direction
        }
        if(y <= 0 || y >= HEIGHT - 1) {
            dy = -dy; // Change vertical direction
        }
    }
}

int main() {
    printf("Welcome to the Pixel Art Generator!\n");
    printf("You will see a bouncing ball animation!\n");
    animateCanvas();
    printf("Animation finished!\n");
    return 0;
}