//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define SHIP_SIZE 3
#define BULLET_SIZE 1

typedef struct Ship {
    int x;
    int y;
    int direction;
    int health;
} Ship;

typedef struct Bullet {
    int x;
    int y;
    int direction;
} Bullet;

Ship ship;
Bullet bullets[100];

void initialize() {
    ship.x = SCREEN_WIDTH / 2;
    ship.y = SCREEN_HEIGHT - 1;
    ship.direction = 0;
    ship.health = 3;

    for (int i = 0; i < 100; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void draw() {
    // Draw ship
    printf("|"
           "|"
           "| "
           "-~-"
           " |"
           " |"
           " |", ship.x, ship.y);

    // Draw bullets
    for (int i = 0; i < 100; i++) {
        if (bullets[i].x != -1 && bullets[i].y != -1) {
            printf("o ", bullets[i].x, bullets[i].y);
        }
    }
}

void move() {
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

    // Boundary checks
    if (ship.x < 0) ship.x = 0;
    if (ship.x >= SCREEN_WIDTH - SHIP_SIZE) ship.x = SCREEN_WIDTH - SHIP_SIZE;
    if (ship.y < 0) ship.y = 0;
    if (ship.y >= SCREEN_HEIGHT - SHIP_SIZE) ship.y = SCREEN_HEIGHT - SHIP_SIZE;
}

void shoot() {
    for (int i = 0; i < 100; i++) {
        if (bullets[i].x == -1 && bullets[i].y == -1) {
            bullets[i].x = ship.x + SHIP_SIZE / 2;
            bullets[i].y = ship.y;
            bullets[i].direction = ship.direction;
            break;
        }
    }
}

int main() {
    initialize();

    while (ship.health > 0) {
        draw();
        move();
        shoot();

        printf("\n");
        sleep(1);
    }

    draw();
    printf("Game Over!");

    return 0;
}