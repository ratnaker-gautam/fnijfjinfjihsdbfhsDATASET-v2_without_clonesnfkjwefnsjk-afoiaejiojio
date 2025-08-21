//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

#define ALIVE 1
#define DEAD 0

typedef struct {
    int x, y;
    int alive;
} Ship;

typedef struct {
    int x, y;
    int alive;
} Bullet;

typedef struct {
    int x, y;
    int alive;
} Alien;

void draw_ship(Ship *ship, int color) {
    int i;
    printf("Ship at (%d, %d) is alive: %d\n", ship->x, ship->y, ship->alive);
    printf(" ");
    for (i = 0; i < 5; i++) {
        printf(" ");
    }
    printf("+");
    for (i = 0; i < 5; i++) {
        printf("-");
    }
    printf("\n");
}

void draw_bullet(Bullet *bullet, int color) {
    int i;
    printf("Bullet at (%d, %d) is alive: %d\n", bullet->x, bullet->y, bullet->alive);
    printf(" ");
    for (i = 0; i < 5; i++) {
        printf(" ");
    }
    printf("+");
    for (i = 0; i < 5; i++) {
        printf("-");
    }
    printf("\n");
}

void draw_alien(Alien *alien, int color) {
    int i;
    printf("Alien at (%d, %d) is alive: %d\n", alien->x, alien->y, alien->alive);
    printf(" ");
    for (i = 0; i < 5; i++) {
        printf(" ");
    }
    printf("+");
    for (i = 0; i < 5; i++) {
        printf("-");
    }
    printf("\n");
}

void move_ship(Ship *ship) {
    int i;
    if (ship->alive) {
        for (i = 0; i < 5; i++) {
            if (ship->x + i >= 0 && ship->x + i < SCREEN_WIDTH) {
                ship->x += i;
                break;
            }
        }
    }
}

void move_bullet(Bullet *bullet) {
    int i;
    if (bullet->alive) {
        for (i = 0; i < 5; i++) {
            if (bullet->x + i >= 0 && bullet->x + i < SCREEN_WIDTH) {
                bullet->x += i;
                break;
            }
        }
    }
}

void move_alien(Alien *alien) {
    int i;
    if (alien->alive) {
        for (i = 0; i < 5; i++) {
            if (alien->x + i >= 0 && alien->x + i < SCREEN_WIDTH) {
                alien->x += i;
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Ship ship;
    Bullet bullet;
    Alien alien;

    ship.x = 40;
    ship.y = 20;
    ship.alive = ALIVE;

    bullet.x = ship.x;
    bullet.y = ship.y - 10;
    bullet.alive = ALIVE;

    alien.x = 10;
    alien.y = 20;
    alien.alive = ALIVE;

    printf("Ship at (%d, %d) is alive: %d\n", ship.x, ship.y, ship.alive);
    printf("Bullet at (%d, %d) is alive: %d\n", bullet.x, bullet.y, bullet.alive);
    printf("Alien at (%d, %d) is alive: %d\n", alien.x, alien.y, alien.alive);

    while (ship.alive == ALIVE) {
        move_ship(&ship);
        move_bullet(&bullet);
        move_alien(&alien);
        printf("Ship at (%d, %d) is alive: %d\n", ship.x, ship.y, ship.alive);
        printf("Bullet at (%d, %d) is alive: %d\n", bullet.x, bullet.y, bullet.alive);
        printf("Alien at (%d, %d) is alive: %d\n", alien.x, alien.y, alien.alive);
        printf("------------------------------------------------------\n");
        printf("Ship at (%d, %d) is alive: %d\n", ship.x, ship.y, ship.alive);
        printf("Bullet at (%d, %d) is alive: %d\n", bullet.x, bullet.y, bullet.alive);
        printf("Alien at (%d, %d) is alive: %d\n", alien.x, alien.y, alien.alive);
    }
    return 0;
}