//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

void draw_invaders(int x, int y) {
    printf(" ");
    for (int i = 0; i < x; i++) {
        printf("=");
    }
    printf("=");
    printf("\n");
    for (int i = 0; i < y; i++) {
        printf("=");
    }
    printf("=");
    printf("\n");
}

int main() {
    int x = 0, y = 0;
    int invaders_x = 0, invaders_y = HEIGHT - 1;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the player loses
    while (1) {
        // Draw the invaders
        draw_invaders(invaders_x, invaders_y);

        // Move the invaders
        invaders_x++;
        if (invaders_x == WIDTH - 1) {
            invaders_y--;
            invaders_x = 0;
        }

        // Check if the player has won
        if (invaders_y == 0) {
            printf("You have won!");
            break;
        }

        // Pause the game
        sleep(0.5);
    }

    return 0;
}