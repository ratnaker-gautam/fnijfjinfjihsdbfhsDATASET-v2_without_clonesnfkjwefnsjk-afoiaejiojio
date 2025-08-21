//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PIXEL 'X'
#define EMPTY '.'

void initCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY; // Fill canvas with empty pixels
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n'); // Move to next line after each row
    }
}

void drawRandomPixels(char canvas[HEIGHT][WIDTH], int numPixels) {
    srand(time(NULL)); // Seed random number generator
    for (int i = 0; i < numPixels; i++) {
        int x = rand() % HEIGHT; // Random x coordinate
        int y = rand() % WIDTH;  // Random y coordinate
        canvas[x][y] = PIXEL; // Set pixel on canvas
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY; // Reset canvas to empty
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH]; 
    int numPixels = (WIDTH * HEIGHT) / 4; // Draw a quarter of the canvas as pixels
    char command[10];

    initCanvas(canvas); // Initialize canvas
    printf("Welcome to the Pixel Art Generator!\n");
    printf("Canvas Size: %dx%d\n", WIDTH, HEIGHT);
    printf("Type 'draw' to generate random pixels, 'clear' to clear the canvas, or 'exit' to quit.\n");
    
    while (1) {
        printf("Enter command: ");
        scanf("%s", command); // Input command
        
        if (strcmp(command, "draw") == 0) {
            drawRandomPixels(canvas, numPixels); // Draw random pixels
            displayCanvas(canvas); // Display canvas
        } else if (strcmp(command, "clear") == 0) {
            clearCanvas(canvas); // Clear canvas
            displayCanvas(canvas); // Show empty canvas
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Pixel Art Generator. Goodbye!\n");
            break; // Exit the loop
        } else {
            printf("Unknown command. Please try again.\n"); // Handle unknown command
        }
    }

    return 0; // Successful execution
}