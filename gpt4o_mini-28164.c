//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Enum for pixel states
typedef enum {
    OFF,
    ON
} PixelState;

// Structure to hold the pixel art canvas
typedef struct {
    PixelState pixels[HEIGHT][WIDTH];
    char color[20];
} Canvas;

// Function to initialize the canvas
void initCanvas(Canvas *canvas) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas->pixels[i][j] = OFF;
        }
    }
}

// Function to set the color
void setColor(Canvas *canvas, const char *color) {
    strcpy(canvas->color, color);
}

// Function to toggle pixel state
void togglePixel(Canvas *canvas, int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas->pixels[y][x] = (canvas->pixels[y][x] == ON) ? OFF : ON;
    }
}

// Function to display the canvas
void displayCanvas(const Canvas *canvas) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas->pixels[i][j] == ON) {
                printf("\033[%sm█", canvas->color); // Print colored pixel
            } else {
                printf("  "); // Empty space for off pixels
            }
        }
        printf("\n");
    }
}

// Function to print instructions
void printInstructions() {
    printf("Pixel Art Generator\n");
    printf("Instructions:\n");
    printf("1. Click on the pixel to toggle it.\n");
    printf("2. Type 'exit' to quit.\n");
    printf("You can change colors by typing: red, green, blue, yellow, or reset\n");
}

// Main function
int main() {
    Canvas canvas;
    initCanvas(&canvas);
    char command[100];

    printInstructions();
    
    // Set default color
    setColor(&canvas, "32"); // Green Color

    while (1) {
        displayCanvas(&canvas);

        printf("Enter a command (x,y) to toggle pixel or color: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        // Check for exit command
        if (strcmp(command, "exit") == 0) {
            break;
        }

        // Check for color change
        if (strcmp(command, "red") == 0) {
            setColor(&canvas, "31");
        } else if (strcmp(command, "green") == 0) {
            setColor(&canvas, "32");
        } else if (strcmp(command, "blue") == 0) {
            setColor(&canvas, "34");
        } else if (strcmp(command, "yellow") == 0) {
            setColor(&canvas, "33");
        } else if (strcmp(command, "reset") == 0) {
            setColor(&canvas, "0");
        } else {
            int x, y;
            if (sscanf(command, "%d,%d", &x, &y) == 2) {
                togglePixel(&canvas, x, y);
            } else {
                printf("Invalid command. Try again.\n");
            }
        }
    }
    
    printf("Exiting Pixel Art Generator. Goodbye!\n");
    return 0;
}