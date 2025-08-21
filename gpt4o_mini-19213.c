//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Function to create a pixel art representation of a house
void drawHouse(char canvas[HEIGHT][WIDTH]) {
    // Clear the canvas
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Draw the roof
    canvas[1][9] = '/';
    canvas[1][10] = '\\';
    canvas[2][8] = '/';
    canvas[2][11] = '\\';
    canvas[3][7] = '/';
    canvas[3][12] = '\\';
    canvas[4][6] = '/';
    canvas[4][13] = '\\';
    
    // Draw the walls
    for (int i = 5; i < 8; i++) {
        for (int j = 6; j < 14; j++) {
            canvas[i][j] = '#';
        }
    }

    // Draw the door
    canvas[6][9] = '#';
    canvas[6][10] = '#';
    canvas[7][9] = '#';
    canvas[7][10] = '#';
    
    // Draw the window
    canvas[5][7] = '#';
    canvas[5][12] = '#';
    canvas[6][7] = '#';
    canvas[6][12] = '#';
}

// Function to display the pixel art
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to create a pixel art representation of a tree
void drawTree(char canvas[HEIGHT][WIDTH]) {
    // Clear the canvas
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Draw the leaves
    canvas[1][10] = '*';
    canvas[1][9] = '*';
    canvas[1][11] = '*';
    canvas[2][8] = '*';
    canvas[2][9] = '*';
    canvas[2][10] = '*';
    canvas[2][11] = '*';
    canvas[2][12] = '*';
    canvas[3][7] = '*';
    canvas[3][8] = '*';
    canvas[3][9] = '*';
    canvas[3][10] = '*';
    canvas[3][11] = '*';
    canvas[3][12] = '*';
    canvas[3][13] = '*';

    // Draw the trunk
    canvas[4][9] = '|';
    canvas[4][10] = '|';
    canvas[5][9] = '|';
    canvas[5][10] = '|';
}

// Main function to control the pixel art display
int main() {
    char canvas[HEIGHT][WIDTH];

    // Create the house
    printf("Drawing house:\n");
    drawHouse(canvas);
    displayCanvas(canvas);
    sleep(3);

    // Create the tree
    printf("\nDrawing tree:\n");
    drawTree(canvas);
    displayCanvas(canvas);
    sleep(3);

    // Create a combined scene
    printf("\nCombined house and tree:\n");
    drawHouse(canvas);
    drawTree(canvas);
    displayCanvas(canvas);

    return 0;
}