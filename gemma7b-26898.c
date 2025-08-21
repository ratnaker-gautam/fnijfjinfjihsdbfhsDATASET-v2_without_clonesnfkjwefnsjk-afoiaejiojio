//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 20

void draw_invaders(int x, int y) {
    // Draw a 2x2 matrix of invaders
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            printf("O ");
        }
        printf("\n");
    }

    // Move the invaders to the specified position
    printf("O ");
    for (int i = 0; i < x; i++) {
        printf(" ");
    }
    printf("O\n");
}

int main() {
    // Initialize the invader's position
    int x = LEFT_BOUND;
    int y = 0;

    // Game loop
    while (1) {
        // Draw the invaders
        draw_invaders(x, y);

        // Move the invaders right
        x++;

        // If the invaders reach the right boundary, they move down
        if (x == RIGHT_BOUND) {
            y++;
            x = LEFT_BOUND;
        }

        // If the invaders reach the bottom boundary, the game is over
        if (y == 5) {
            printf("Game Over!");
            break;
        }

        // Pause the game
        sleep(1);
    }

    return 0;
}