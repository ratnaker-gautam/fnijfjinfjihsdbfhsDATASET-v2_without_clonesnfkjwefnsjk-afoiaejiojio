//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Define colors using ASCII characters
const char *colors[] = {
    " ",  // background
    "*",  // color 1
    "+",  // color 2
    "o",  // color 3
    "#",  // color 4
    "%",  // color 5
    "@",  // color 6
    "&",  // color 7
    "$",  // color 8
    "@"   // color 9, colorful flower
};

// Function to initialize the pixel art grid
void initGrid(char grid[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;  // Start all as background
        }
    }
}

// Function to print the pixel art grid
void printGrid(char grid[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%s ", colors[grid[i][j]]);
        }
        printf("\n");
    }
}

// Function to generate random pixel art
void generatePixelArt(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));  // Seed for random number generation
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            // Randomly choose a color from 0 to 9
            grid[i][j] = rand() % 10;
        }
    }
}

// Function to draw a smiley face
void drawSmiley(char grid[HEIGHT][WIDTH]) {
    // Eyes
    grid[3][5] = 5;  // Left eye
    grid[3][6] = 5;  // Right eye
    
    // Mouth
    grid[6][4] = 6;  
    grid[6][5] = 6;  
    grid[6][6] = 6;  
    grid[7][5] = 6;  // Smile bends down
}

// Function to clean the console screen
void clearScreen() {
    printf("\033[H\033[J");
}

int main() {
    char grid[HEIGHT][WIDTH];
    
    clearScreen();  // Clear the screen
    initGrid(grid); // Initialize the grid
    
    generatePixelArt(grid); // Generate random pixel art
    
    printf("Random Pixel Art:\n");
    printGrid(grid);  // Print the random art
    
    // Adding a smiley face
    printf("\nSmiley Face Added:\n");
    drawSmiley(grid); // Draw smiley
    printGrid(grid);  // Print the grid with smiley face
    
    return 0;
}