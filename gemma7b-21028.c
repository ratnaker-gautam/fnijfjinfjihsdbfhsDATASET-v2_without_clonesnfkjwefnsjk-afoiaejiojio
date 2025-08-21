//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 80

#define UP_BOUND 2
#define DOWN_BOUND 24

#define BULLET_SPEED 5
#define SHIP_SPEED 3

#define NUM_BULLETS 5

typedef struct Bullet {
    int x;
    int y;
    int direction;
} Bullet;

typedef struct Ship {
    int x;
    int y;
    int direction;
    int health;
} Ship;

Ship ship;
Bullet bullets[NUM_BULLETS];

void initialize() {
    ship.x = RIGHT_BOUND / 2;
    ship.y = DOWN_BOUND - 1;
    ship.direction = 1;
    ship.health = 3;

    for (int i = 0; i < NUM_BULLETS; i++) {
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

    if (ship.x < LEFT_BOUND) {
        ship.direction = 2;
    } else if (ship.x > RIGHT_BOUND) {
        ship.direction = 1;
    }

    if (ship.y < UP_BOUND) {
        ship.direction = 4;
    } else if (ship.y > DOWN_BOUND) {
        ship.direction = 3;
    }
}

void shoot() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        if (bullets[i].x == -1) {
            bullets[i].x = ship.x;
            bullets[i].y = ship.y;
            bullets[i].direction = ship.direction;
            break;
        }
    }
}

void update_bullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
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

        if (bullets[i].x < LEFT_BOUND || bullets[i].x > RIGHT_BOUND) {
            bullets[i].direction = 1 - bullets[i].direction;
        }

        if (bullets[i].y < UP_BOUND || bullets[i].y > DOWN_BOUND) {
            bullets[i].direction = 3 - bullets[i].direction;
        }
    }
}

void draw() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        if (bullets[i].x != -1) {
            printf("* ");
        }
    }

    printf("S ");
    printf("%c ", ship.direction);
    printf("Health: %d", ship.health);

    printf("\n");
}

int main() {
    initialize();

    srand(time(NULL));

    while (ship.health > 0) {
        move_ship();
        shoot();
        update_bullets();
        draw();

        sleep(0.1);
    }

    printf("Game Over!");

    return 0;
}