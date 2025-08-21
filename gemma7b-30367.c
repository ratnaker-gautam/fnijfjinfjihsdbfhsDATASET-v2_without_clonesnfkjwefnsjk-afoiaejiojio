//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define invader_SIZE 5

typedef struct invader {
    int x, y, direction, speed;
} invader;

invader invaders[invader_SIZE];

void initialize_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        invaders[i].x = i;
        invaders[i].y = 0;
        invaders[i].direction = 1;
        invaders[i].speed = 1;
    }
}

void move_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case 2:
                invaders[i].x--;
                break;
            case 3:
                invaders[i].y++;
                break;
            case 4:
                invaders[i].y--;
                break;
        }

        if (invaders[i].x >= GRID_SIZE - 1 || invaders[i].x <= 0) {
            invaders[i].direction *= -1;
        }

        if (invaders[i].y >= GRID_SIZE - 1) {
            invaders[i].direction = 4;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        printf("O ");
    }
    printf("\n");
}

int main() {
    initialize_invaders();

    for (int i = 0; i < 100; i++) {
        move_invaders();
        draw_invaders();
        sleep(0.1);
    }

    return 0;
}