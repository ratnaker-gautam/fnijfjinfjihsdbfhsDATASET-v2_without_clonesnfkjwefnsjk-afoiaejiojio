//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define BULLET_SPEED 5
#define SHIP_SPEED 3

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BORDER_WIDTH 2

typedef struct Ship {
    int x;
    int y;
    int direction;
} Ship;

Ship ship;

void initializeShip() {
    ship.x = SCREEN_WIDTH / 2;
    ship.y = SCREEN_HEIGHT - 1;
    ship.direction = 1;
}

void drawShip() {
    for (int x = ship.x - SHIP_WIDTH / 2; x < ship.x + SHIP_WIDTH / 2; x++) {
        for (int y = ship.y - SHIP_HEIGHT / 2; y < ship.y + SHIP_HEIGHT / 2; y++) {
            printf("%c", '#');
        }
    }
}

void moveShip() {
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
}

void handleBorder() {
    if (ship.x < BORDER_WIDTH) {
        ship.direction = 2;
    } else if (ship.x > SCREEN_WIDTH - BORDER_WIDTH) {
        ship.direction = 1;
    }

    if (ship.y < BORDER_WIDTH) {
        ship.direction = 4;
    } else if (ship.y > SCREEN_HEIGHT - BORDER_WIDTH) {
        ship.direction = 3;
    }
}

void drawBorder() {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            if (x == 0 || x == SCREEN_WIDTH - 1 || y == 0 || y == SCREEN_HEIGHT - 1) {
                printf("%c", '*');
            } else {
                printf("%c", '.');
            }
        }
        printf("\n");
    }
}

int main() {
    initializeShip();

    while (1) {
        drawBorder();
        drawShip();

        moveShip();
        handleBorder();

        printf("\n");
    }

    return 0;
}