//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 63
#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

#define MAX_BULLETS 10

typedef struct Ship {
    int x;
    int y;
    int direction;
    int bullets[MAX_BULLETS];
    int num_bullets;
} Ship;

Ship createShip() {
    Ship ship;
    ship.x = RIGHT_BOUND / 2;
    ship.y = 0;
    ship.direction = 1;
    ship.num_bullets = 0;

    return ship;
}

void moveShip(Ship *ship) {
    switch (ship->direction) {
        case 1:
            ship->x++;
            break;
        case -1:
            ship->x--;
            break;
    }

    if (ship->x < LEFT_BOUND) {
        ship->direction = -1;
    } else if (ship->x > RIGHT_BOUND) {
        ship->direction = 1;
    }
}

void shootBullet(Ship *ship) {
    if (ship->num_bullets < MAX_BULLETS) {
        ship->bullets[ship->num_bullets++] = ship->x + SHIP_WIDTH / 2;
    }
}

int main() {
    Ship ship = createShip();

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        moveShip(&ship);
        shootBullet(&ship);

        printf("Ship: (%d, %d)\n", ship.x, ship.y);
        printf("Bullets:");
        for (int j = 0; j < ship.num_bullets; j++) {
            printf(", (%d, %d)", ship.bullets[j], ship.bullets[j] - ship.x);
        }
        printf("\n");
    }

    return 0;
}