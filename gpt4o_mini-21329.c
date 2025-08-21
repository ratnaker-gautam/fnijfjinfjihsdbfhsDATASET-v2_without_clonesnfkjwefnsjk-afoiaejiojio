//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEIGHT 20
#define SCREEN_WIDTH 40

void drawBranch(int height, int maxHeight, int position) {
    if (height > maxHeight) {
        return; // Base case: stop recursion
    }
    
    // Draw the trunk of the tree
    for (int i = 0; i < height; i++) {
        // Create a line of spaces leading to the trunk
        for(int j = 0; j < position; j++) {
            printf(" ");
        }
        printf("|"); // Draw trunk line
        printf("\n");
    }

    // Recursive cases to draw branches
    drawBranch(height + 1, maxHeight, position - 1);
    
    // Draw the leaves at the end of this branch
    for(int j = 0; j < position; j++) {
        printf(" ");
    }
    printf("*"); // Draw leaves
    printf("\n");
    
    // Recursive case for right branches
    drawBranch(height + 1, maxHeight, position + 1);
}

void clearScreen() {
    printf("\033[H\033[J");
}

int main() {
    clearScreen();
    
    int height = 1; // Start height
    int maxHeight = MAX_HEIGHT; // Set the maximum height of the tree
    
    printf("Generating Pixel Art - Fractal Tree Pattern\n");
    printf("===========================================\n");
    
    drawBranch(height, maxHeight, SCREEN_WIDTH / 2); // Start from the center
    
    printf("\nDone!\n");
    return 0;
}