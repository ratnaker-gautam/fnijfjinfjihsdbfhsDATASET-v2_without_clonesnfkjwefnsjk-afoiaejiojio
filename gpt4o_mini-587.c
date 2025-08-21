//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Function to initialize the canvas
void initCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to print the canvas
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to draw a heart shape
void drawHeart(char canvas[HEIGHT][WIDTH]) {
    const char heartShape[HEIGHT][WIDTH] = {
        "   **   **   ",
        " *    *    * ",
        "*           *",
        " *         * ",
        "   *     *   ",
        "     * *     ",
        "      *      ",
        "              ",
        "              ",
        "              "
    };
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // If the heart shape has a '*' character, copy it to canvas
            if (heartShape[i][j] == '*') {
                canvas[i][j] = '*';
            }
        }
    }
}

// Function to create a romantic message
void romanticMessage(char* message) {
    printf("\n");
    char* head = "💖 Romantic Pixel Art 💖";
    printf("%s\n", head);
    printf("%s\n", message);
    printf("\n");
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Initialize canvas
    initCanvas(canvas);

    // Draw heart on canvas
    drawHeart(canvas);

    // Display a romantic message
    romanticMessage("Love is like a beautiful painting.");

    // Print the canvas with heart
    printCanvas(canvas);

    return 0;
}