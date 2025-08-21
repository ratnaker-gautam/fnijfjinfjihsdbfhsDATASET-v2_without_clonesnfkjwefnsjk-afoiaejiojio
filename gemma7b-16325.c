//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1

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
    printf("\n");
}

int main() {
    int x = 50;
    int y = 10;
    int invaders_x = 0;
    int invaders_y = 0;
    int direction = RIGHT;

    draw_invaders(x, y);

    while (1) {
        // Move invaders
        invaders_x++;
        if (invaders_x >= x - 1) {
            direction = LEFT;
            invaders_y++;
        } else if (invaders_x <= 0) {
            direction = RIGHT;
            invaders_y++;
        }

        draw_invaders(x, y);

        // Check if the invaders have reached the bottom
        if (invaders_y >= y - 1) {
            printf("Game Over!");
            break;
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}