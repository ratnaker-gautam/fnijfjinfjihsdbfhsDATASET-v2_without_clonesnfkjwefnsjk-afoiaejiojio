//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 25
#define SCREEN_HEIGHT 20

typedef struct invader_s {
    int x;
    int y;
    int direction;
} invader_t;

invader_t invaders[50];

void initialize_invaders(void) {
    for (int i = 0; i < 50; i++) {
        invaders[i].x = -1;
        invaders[i].y = -1;
        invaders[i].direction = 0;
    }
}

void move_invaders(void) {
    for (int i = 0; i < 50; i++) {
        switch (invaders[i].direction) {
            case 0:
                invaders[i].x++;
                break;
            case 1:
                invaders[i].x--;
                break;
            case 2:
                invaders[i].y++;
                break;
            case 3:
                invaders[i].y--;
                break;
        }

        if (invaders[i].x >= SCREEN_WIDTH - 1) {
            invaders[i].direction = 1;
        }

        if (invaders[i].x <= 0) {
            invaders[i].direction = 0;
        }

        if (invaders[i].y >= SCREEN_HEIGHT - 1) {
            invaders[i].direction = 3;
        }

        if (invaders[i].y <= 0) {
            invaders[i].direction = 2;
        }
    }
}

void draw_invaders(void) {
    for (int i = 0; i < 50; i++) {
        if (invaders[i].x != -1 && invaders[i].y != -1) {
            printf("%c", invaders[i].x + 1);
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main(void) {
    initialize_invaders();

    while (1) {
        move_invaders();
        draw_invaders();

        if (invaders[0].x >= SCREEN_WIDTH - 1) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}