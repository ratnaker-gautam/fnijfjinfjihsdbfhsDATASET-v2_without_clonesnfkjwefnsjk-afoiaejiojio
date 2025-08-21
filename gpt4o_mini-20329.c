//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 30

void drawSkyline();
void drawMatrix();
void drawDrones();
void clearScreen();

int main() {
    // Seed random number generator for drones
    srand((unsigned int)time(NULL));
    
    while (1) {
        clearScreen();
        drawSkyline();
        drawMatrix();
        drawDrones();
        
        // Create a delay to animate the scene
        usleep(100000); // 100 milliseconds
    }
    
    return 0;
}

void drawSkyline() {
    printf("\033[0;34m"); // Set color to blue
    for (int i = 0; i < WIDTH; i++) {
        if (rand() % 10 < 5) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");
    
    for (int i = 0; i < HEIGHT - 5; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j > 0 && rand() % 10 < 2) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    
    printf("\033[0m"); // Reset color
}

void drawMatrix() {
    printf("\033[0;32m"); // Set color to green
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 10 < 1) {
                printf("%c", 32 + (rand() % 94)); // Printable characters
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\033[0m"); // Reset color
}

void drawDrones() {
    printf("\033[0;33m"); // Set color to yellow

    // Draw drones randomly across the screen
    for (int count = 0; count < 5; count++) {
        int droneX = rand() % WIDTH;
        int droneY = rand() % (HEIGHT - 5);
        
        // Simulate a drone with a simple pattern
        if (droneY < HEIGHT - 1) {
            printf("\033[%d;%dH", droneY, droneX); // Move cursor
            printf("^");
            printf("\033[%d;%dH", droneY + 1, droneX); // Move cursor
            printf("o");
            printf("\033[%d;%dH", droneY + 2, droneX); // Move cursor
            printf("v");
        }
    }

    printf("\033[0m"); // Reset color
}

void clearScreen() {
    printf("\033[H\033[J"); // Clear screen
}