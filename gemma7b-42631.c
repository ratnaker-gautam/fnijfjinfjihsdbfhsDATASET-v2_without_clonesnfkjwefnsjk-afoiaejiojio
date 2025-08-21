//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

#define NUM_INvaders 10

typedef struct invader {
    int x, y;
    int dx, dy;
    int state;
} invader;

invader invaders[NUM_INvaders];

void initialize_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        invaders[i].x = WIDTH / 2 - i;
        invaders[i].y = HEIGHT - 1;
        invaders[i].dx = 1;
        invaders[i].dy = -1;
        invaders[i].state = 0;
    }
}

void update_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;

        if (invaders[i].x >= WIDTH - 1) {
            invaders[i].dx = -1;
        } else if (invaders[i].x <= 0) {
            invaders[i].dx = 1;
        }

        if (invaders[i].y <= 0) {
            invaders[i].dy = 1;
            invaders[i].state = 1;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        printf("%c", invaders[i].state ? 'X' : '.');
    }
    printf("\n");
}

int main() {
    initialize_invaders();

    for (int i = 0; i < 100; i++) {
        update_invaders();
        draw_invaders();
    }

    return 0;
}