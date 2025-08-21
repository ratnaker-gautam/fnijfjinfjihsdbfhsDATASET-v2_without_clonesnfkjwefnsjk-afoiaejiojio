//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define DOWN 2

typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

invader invaders[5] = {
    {0, 0, LEFT},
    {2, 0, RIGHT},
    {4, 0, LEFT},
    {6, 0, RIGHT},
    {8, 0, LEFT}
};

void draw_invaders() {
    for (int i = 0; i < 5; i++) {
        switch (invaders[i].direction) {
            case LEFT:
                printf("←");
                break;
            case RIGHT:
                printf("→");
                break;
            case DOWN:
                printf("↓");
                break;
        }
    }
    printf("\n");
}

void move_invaders() {
    for (int i = 0; i < 5; i++) {
        switch (invaders[i].direction) {
            case LEFT:
                invaders[i].x--;
                break;
            case RIGHT:
                invaders[i].x++;
                break;
            case DOWN:
                invaders[i].y++;
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    int score = 0;

    while (1) {
        draw_invaders();
        move_invaders();

        // Check if the invaders have reached the bottom of the screen
        for (int i = 0; i < 5; i++) {
            if (invaders[i].y > 5) {
                printf("Game Over!\n");
                return 0;
            }
        }

        // Check if the player has shot down all the invaders
        for (int i = 0; i < 5; i++) {
            if (invaders[i].x == -1) {
                score++;
            }
        }

        // Pause the game for a random amount of time
        int pause = rand() % 100;
        sleep(pause);
    }
}