//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

// Function to initialize the pixel canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Function to draw a pixel on the canvas
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;  
    }
}

// Function to display the pixel art
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    system("clear");  // Clear the terminal for better visibility
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

// Function to generate a simple pixel pattern (a smiley face)
void generateSmileyFace(char canvas[HEIGHT][WIDTH]) {
    // Draw face outline
    for (int x = 10; x < 30; x++) {
        for (int y = 5; y < 15; y++) {
            if ((x - 20) * (x - 20) + (y - 10) * (y - 10) <= 100) {
                drawPixel(canvas, x, y, 'O');
            }
        }
    }
    
    // Draw eyes
    drawPixel(canvas, 15, 8, 'X'); // Left eye
    drawPixel(canvas, 25, 8, 'X'); // Right eye

    // Draw mouth
    for (int x = 15; x < 25; x++) {
        drawPixel(canvas, x, 13, '_'); // Mouth
    }

    // Draw smile
    drawPixel(canvas, 15, 13, ' '); // Corner of the mouth
    drawPixel(canvas, 25, 13, ' '); // Corner of the mouth
    drawPixel(canvas, 20, 14, ' '); // Middle of the smile
}

// Main function to execute the program
int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);
    generateSmileyFace(canvas);

    while (1) {
        displayCanvas(canvas);
        usleep(500000); // Sleep for 500 milliseconds
    }

    return 0;
}