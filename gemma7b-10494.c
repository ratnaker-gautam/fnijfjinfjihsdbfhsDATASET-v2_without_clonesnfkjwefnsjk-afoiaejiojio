//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define invader_SIZE 5

typedef struct invader {
    int x, y;
    int dir;
} invader;

invader invaders[invader_SIZE];

void initialize_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        invaders[i].x = 0;
        invaders[i].y = MAP_SIZE - 1;
        invaders[i].dir = 1;
    }
}

void move_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        switch (invaders[i].dir) {
            case 1:
                invaders[i].x++;
                break;
            case 2:
                invaders[i].x--;
                break;
            case 3:
                invaders[i].y--;
                break;
            case 4:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x >= MAP_SIZE - 1) {
            invaders[i].dir = 2;
        } else if (invaders[i].x <= 0) {
            invaders[i].dir = 1;
        }

        if (invaders[i].y <= 0) {
            invaders[i].dir = 4;
        } else if (invaders[i].y >= MAP_SIZE - 1) {
            invaders[i].dir = 3;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        printf("o ");
    }
    printf("\n");
}

int main() {
    initialize_invaders();

    while (1) {
        move_invaders();
        draw_invaders();

        // Check if invaders have reached the end of the map
        for (int i = 0; i < invader_SIZE; i++) {
            if (invaders[i].x >= MAP_SIZE - 1) {
                printf("Game Over!");
                break;
            }
        }

        // Pause for a bit
        sleep(1);
    }

    return 0;
}