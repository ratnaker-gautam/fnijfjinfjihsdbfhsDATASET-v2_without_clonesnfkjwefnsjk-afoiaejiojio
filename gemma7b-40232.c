//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

#define NUM_BULLETS 10

typedef struct Ship {
    int x;
    int y;
    int direction;
} Ship;

typedef struct Bullet {
    int x;
    int y;
    int direction;
} Bullet;

Ship ship;
Bullet bullets[NUM_BULLETS];

void initialize() {
    ship.x = SCREEN_WIDTH / 2;
    ship.y = SCREEN_HEIGHT - 1;
    ship.direction = 1;

    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void draw() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (x == ship.x && y == ship.y) {
                printf("S");
            } else if (bullets[0].x == x && bullets[0].y == y) {
                printf("B");
            } else {
                printf(".");
            }
        }

        printf("\n");
    }
}

void update() {
    switch (ship.direction) {
        case 1:
            ship.x++;
            break;
        case 2:
            ship.x--;
            break;
        case 3:
            ship.y--;
            break;
        case 4:
            ship.y++;
            break;
    }

    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].x += bullets[i].direction * 2;
    }
}

int main() {
    initialize();

    while (1) {
        draw();
        update();

        if (ship.x >= SCREEN_WIDTH - SHIP_WIDTH || ship.x <= 0) {
            ship.direction = 2 - ship.direction;
        }

        if (ship.y <= 0) {
            ship.direction = 4 - ship.direction;
        }

        if (bullets[0].x >= SCREEN_WIDTH || bullets[0].x <= 0) {
            bullets[0].direction = -bullets[0].direction;
        }

        if (bullets[0].y <= 0) {
            bullets[0].direction = 4 - bullets[0].direction;
        }

        if (bullets[0].x == ship.x && bullets[0].y == ship.y) {
            printf("Game Over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}