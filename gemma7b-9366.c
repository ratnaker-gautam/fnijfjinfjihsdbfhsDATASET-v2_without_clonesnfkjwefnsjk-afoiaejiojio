//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

#define NUM_INvaders 10

typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

invader invaders[NUM_INvaders];

void initialize_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].direction = rand() % 2;
    }
}

void move_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        switch (invaders[i].direction) {
            case 0:
                invaders[i].x++;
                break;
            case 1:
                invaders[i].x--;
                break;
        }

        if (invaders[i].x >= WIDTH - 1) {
            invaders[i].direction = 1;
        } else if (invaders[i].x <= 0) {
            invaders[i].direction = 0;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        printf("%c", invaders[i].x + 1);
    }

    printf("\n");
}

int main() {
    initialize_invaders();

    while (1) {
        move_invaders();
        draw_invaders();

        if (invaders[0].y >= HEIGHT - 1) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}