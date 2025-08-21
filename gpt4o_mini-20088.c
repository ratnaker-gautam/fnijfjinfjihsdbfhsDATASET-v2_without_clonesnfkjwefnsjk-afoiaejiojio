//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

// Define colors
#define RED     1
#define GREEN   2
#define BLUE    3
#define YELLOW  4
#define CYAN    5
#define MAGENTA 6
#define BLACK   0

// Define a pixel structure
typedef struct {
    int color;
} Pixel;

// Function prototypes
void initCanvas(Pixel canvas[HEIGHT][WIDTH]);
void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, int color);
void printCanvas(Pixel canvas[HEIGHT][WIDTH]);
void createPattern(Pixel canvas[HEIGHT][WIDTH]);
void cleanCanvas(Pixel canvas[HEIGHT][WIDTH]);

int main() {
    Pixel canvas[HEIGHT][WIDTH];

    // Initialize the canvas
    initCanvas(canvas);

    // Create a pixel art pattern
    createPattern(canvas);

    // Print the pixel art
    printCanvas(canvas);

    // Clean up the canvas (optional)
    cleanCanvas(canvas);

    return 0;
}

// Initializes the canvas with BLACK pixels
void initCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j].color = BLACK;
        }
    }
}

// Draws a single pixel on the canvas
void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].color = color;
    }
}

// Prints the pixel art canvas to the console
void printCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (canvas[i][j].color) {
                case RED:
                    printf("\033[31m██\033[0m");
                    break;
                case GREEN:
                    printf("\033[32m██\033[0m");
                    break;
                case BLUE:
                    printf("\033[34m██\033[0m");
                    break;
                case YELLOW:
                    printf("\033[33m██\033[0m");
                    break;
                case CYAN:
                    printf("\033[36m██\033[0m");
                    break;
                case MAGENTA:
                    printf("\033[35m██\033[0m");
                    break;
                case BLACK:
                default:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

// Creates a random pixel pattern
void createPattern(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int randomColor = rand() % 7; // Generate a random color
            drawPixel(canvas, j, i, randomColor);
        }
    }

    // Add a simple pattern (smiley face)
    drawPixel(canvas, 4, 4, BLACK);
    drawPixel(canvas, 5, 4, BLACK);
    drawPixel(canvas, 6, 4, BLACK);
    drawPixel(canvas, 7, 4, BLACK);
    
    drawPixel(canvas, 4, 5, YELLOW);
    drawPixel(canvas, 5, 5, YELLOW);
    drawPixel(canvas, 6, 5, YELLOW);
    
    drawPixel(canvas, 4, 6, YELLOW);
    drawPixel(canvas, 6, 6, YELLOW);
    drawPixel(canvas, 5, 6, BLACK);
    drawPixel(canvas, 5, 7, YELLOW);
}

// Cleans the canvas and resets it to BLACK
void cleanCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j].color = BLACK;
        }
    }
}