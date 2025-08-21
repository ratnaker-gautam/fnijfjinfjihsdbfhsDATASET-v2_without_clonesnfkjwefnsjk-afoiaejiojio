//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

void draw_invaders(int x, int y) {
    printf(" ");
    for (int i = 0; i < x; i++) {
        printf("%c ", 219);
    }
    printf("%c\n", 240);
    for (int i = 0; i < y; i++) {
        printf(" ");
        for (int j = 0; j < x; j++) {
            printf("%c ", 219);
        }
        printf("\n");
    }
}

int main() {
    int x = RIGHT_BOUND;
    int y = 5;
    int score = 0;

    draw_invaders(x, y);

    // Game loop
    while (1) {
        // Move invaders
        x++;
        if (x >= RIGHT_BOUND) {
            x = LEFT_BOUND;
        }

        // Draw invaders
        draw_invaders(x, y);

        // Check if invaders have reached the bottom
        if (y == 0) {
            printf("Game Over! Your score is: %d", score);
            break;
        }

        // Increment score if invaders reach the top
        if (y == 5) {
            score++;
        }

        // Pause
        sleep(1);
    }

    return 0;
}