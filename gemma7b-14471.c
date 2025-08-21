//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define BULLET_SIZE 5
#define SHIP_SIZE 3

#define SHIP_SPEED 3
#define BULLET_SPEED 5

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
Bullet bullet;

void initializeGame() {
    ship.x = MAX_WIDTH / 2;
    ship.y = MAX_HEIGHT - 1;
    ship.direction = 0;

    bullet.x = ship.x;
    bullet.y = ship.y - 1;
    bullet.direction = 1;
}

void moveShip() {
    switch (ship.direction) {
        case 0:
            ship.x--;
            break;
        case 1:
            ship.x++;
            break;
        case 2:
            ship.y--;
            break;
        case 3:
            ship.y++;
            break;
    }
}

void moveBullet() {
    switch (bullet.direction) {
        case 0:
            bullet.x--;
            break;
        case 1:
            bullet.x++;
            break;
        case 2:
            bullet.y--;
            break;
        case 3:
            bullet.y++;
            break;
    }
}

void drawGame() {
    system("clear");

    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            if (x == bullet.x && y == bullet.y) {
                printf("O ");
            } else if (x == ship.x && y == ship.y) {
                printf("S ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }

    printf("Score: %d", 0);
}

int main() {
    initializeGame();

    while (1) {
        moveShip();
        moveBullet();
        drawGame();

        if (bullet.x < 0 || bullet.x >= MAX_WIDTH) {
            bullet.direction = (bullet.direction + 1) % 4;
        }

        if (bullet.y < 0) {
            bullet.direction = (bullet.direction + 1) % 4;
        }

        if (bullet.x == ship.x && bullet.y == ship.y) {
            printf("GAME OVER!");
            break;
        }
    }

    return 0;
}