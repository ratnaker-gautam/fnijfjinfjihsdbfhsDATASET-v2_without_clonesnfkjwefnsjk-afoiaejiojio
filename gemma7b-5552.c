//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: systematic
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
    ship.direction = 0;

    for (int i = 0; i < 100; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void moveShip() {
    switch (ship.direction) {
        case 0:
            ship.x++;
            break;
        case 1:
            ship.x--;
            break;
        case 2:
            ship.y--;
            break;
        case 3:
            ship.y++;
            break;
    }

    if (ship.x < 0) {
        ship.direction = 1;
    } else if (ship.x >= MAX_WIDTH - SHIP_SIZE) {
        ship.direction = 0;
    }

    if (ship.y < 0) {
        ship.direction = 3;
    } else if (ship.y >= MAX_HEIGHT - SHIP_SIZE) {
        ship.direction = 2;
    }
}

void shootBullet() {
    for (int i = 0; i < 100; i++) {
        if (bullets[i].x == -1 && bullets[i].y == -1) {
            bullets[i].x = ship.x;
            bullets[i].y = ship.y;
            bullets[i].direction = ship.direction;
            break;
        }
    }
}

void updateBullets() {
    for (int i = 0; i < 100; i++) {
        switch (bullets[i].direction) {
            case 0:
                bullets[i].x++;
                break;
            case 1:
                bullets[i].x--;
                break;
            case 2:
                bullets[i].y--;
                break;
            case 3:
                bullets[i].y++;
                break;
        }

        if (bullets[i].x < 0 || bullets[i].x >= MAX_WIDTH) {
            bullets[i].direction = 1 - bullets[i].direction;
        }

        if (bullets[i].y < 0) {
            bullets[i].direction = 3;
        }
    }
}

void draw() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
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

int main() {
    initialize();

    while (1) {
        moveShip();
        shootBullet();
        updateBullets();
        draw();

        sleep(0.1);
    }

    return 0;
}