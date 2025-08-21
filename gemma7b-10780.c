//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

// Define the invader structure
typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

// Define the invader movement direction
enum direction { LEFT, RIGHT, UP, DOWN };

// Global variables
invader invaders[10];
int numInvaders = 0;
int invaderSpeed = 1;
int invaderYPos = 0;

void initializeInvaders() {
    numInvaders = 0;
    for (int i = 0; i < 10; i++) {
        invaders[i].x = i * 5;
        invaders[i].y = invaderYPos;
        invaders[i].direction = RIGHT;
    }
}

void moveInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        switch (invaders[i].direction) {
            case LEFT:
                invaders[i].x--;
                break;
            case RIGHT:
                invaders[i].x++;
                break;
            case UP:
                invaders[i].y--;
                break;
            case DOWN:
                invaders[i].y++;
                break;
        }

        // Boundary checking
        if (invaders[i].x < 0) {
            invaders[i].direction = RIGHT;
        } else if (invaders[i].x >= SCREEN_WIDTH - 1) {
            invaders[i].direction = LEFT;
        }

        if (invaders[i].y < 0) {
            invaders[i].direction = DOWN;
        } else if (invaders[i].y >= SCREEN_HEIGHT - 1) {
            invaders[i].direction = UP;
        }
    }
}

void drawInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        printf("o ");
    }
    printf("\n");
}

int main() {
    initializeInvaders();

    // Game loop
    while (1) {
        moveInvaders();
        drawInvaders();

        // Check if the invaders have reached the bottom of the screen
        if (invaders[0].y >= SCREEN_HEIGHT - 1) {
            // Game over
            printf("Game over!\n");
            break;
        }

        // Pause
        sleep(invaderSpeed);
    }

    return 0;
}