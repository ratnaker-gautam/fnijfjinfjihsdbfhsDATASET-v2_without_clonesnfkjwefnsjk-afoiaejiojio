//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 20
#define WIDTH 20

// Define pixel characters
#define BACKGROUND ' '
#define ARMOR '#'
#define HELMET '^'
#define SWORD '|'
#define SHIELD 'O'
#define BRAVE 'B'

// Function to initialize the pixel art with background
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            canvas[i][j] = BACKGROUND;
}

// Function to draw the brave warrior on the canvas
void drawBraveWarrior(char canvas[HEIGHT][WIDTH]) {
    // Drawing the helmet
    canvas[2][9] = HELMET;
    canvas[2][10] = HELMET;
    canvas[3][8] = HELMET;
    canvas[3][11] = HELMET;
    canvas[4][7] = HELMET;
    canvas[4][12] = HELMET;
    
    // Drawing the armor
    for (int i = 5; i < 10; i++) {
        canvas[i][8] = ARMOR;
        canvas[i][11] = ARMOR;
    }
    
    // Draw arms
    canvas[6][7] = ARMOR;
    canvas[6][12] = ARMOR;
    
    // Draw sword
    for (int i = 5; i < 15; i++) {
        canvas[i][6] = SWORD;
    }
    
    // Draw shield
    canvas[7][13] = SHIELD;
    
    // Draw legs
    canvas[10][9] = BRAVE;
    canvas[10][10] = BRAVE;
    canvas[11][9] = BRAVE;
    canvas[11][10] = BRAVE;
}

// Function to print the canvas
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    
    // Initialize pixel art canvas
    initializeCanvas(canvas);
    
    // Draw the brave warrior on the canvas
    drawBraveWarrior(canvas);
    
    // Print the pixel art
    printCanvas(canvas);
    
    return 0;
}