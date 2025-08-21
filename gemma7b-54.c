//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define invader_SIZE 10
#define invader_SPEED 5

typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

invader invaders[invader_SIZE];

void initialize_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        invaders[i].x = SCREEN_WIDTH / 2 - invader_SIZE / 2 + i;
        invaders[i].y = SCREEN_HEIGHT - 1;
        invaders[i].direction = 1;
    }
}

void move_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case -1:
                invaders[i].x--;
                break;
        }

        if (invaders[i].x >= SCREEN_WIDTH - invader_SIZE || invaders[i].x <= 0) {
            invaders[i].direction *= -1;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        printf("%c", '#');
    }

    printf("\n");
}

int main() {
    initialize_invaders();

    while (1) {
        move_invaders();
        draw_invaders();

        if (invaders[0].y <= 0) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}