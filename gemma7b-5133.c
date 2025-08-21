//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define BULLET_SIZE 5
#define SHIP_SIZE 3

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
Bullet bullets[100];

void initialize() {
    ship.x = MAX_WIDTH / 2;
    ship.y = MAX_HEIGHT - 1;
    ship.direction = 1;

    for (int i = 0; i < 100; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void move_ship() {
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

    if (ship.x < 0) {
        ship.direction = 2;
    } else if (ship.x >= MAX_WIDTH - SHIP_SIZE) {
        ship.direction = 1;
    }

    if (ship.y < 0) {
        ship.direction = 4;
    } else if (ship.y >= MAX_HEIGHT - SHIP_SIZE) {
        ship.direction = 3;
    }
}

void shoot() {
    for (int i = 0; i < 100; i++) {
        if (bullets[i].x == -1 && bullets[i].y == -1) {
            bullets[i].x = ship.x + SHIP_SIZE;
            bullets[i].y = ship.y;
            bullets[i].direction = ship.direction;
            break;
        }
    }
}

void update() {
    move_ship();
    shoot();
}

void draw() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            int is_ship = 0;
            for (int i = 0; i < 100; i++) {
                if (bullets[i].x == x && bullets[i].y == y) {
                    is_ship = 1;
                }
            }

            if (is_ship) {
                printf("S");
            } else if (x == ship.x && y == ship.y) {
                printf("O");
            } else {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        update();
        draw();

        if (rand() % 100 == 0) {
            // Spawn a bullet
            bullets[0].x = rand() % MAX_WIDTH;
            bullets[0].y = 0;
            bullets[0].direction = rand() % 2;
        }

        // Check if the ship has been destroyed
        for (int i = 0; i < 100; i++) {
            if (bullets[i].x == ship.x && bullets[i].y == ship.y) {
                printf("Game Over!");
                return 0;
            }
        }
    }

    return 0;
}