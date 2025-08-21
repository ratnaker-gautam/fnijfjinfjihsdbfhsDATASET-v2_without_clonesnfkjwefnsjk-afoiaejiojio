//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 80
#define TOP_BOUND 0
#define BOTTOM_BOUND 20

#define BULLET_SPEED 5
#define SHIP_SPEED 3

struct ship {
    int x;
    int y;
    int direction;
};

void initialize_ship(struct ship *ship) {
    ship->x = RIGHT_BOUND / 2;
    ship->y = TOP_BOUND;
    ship->direction = 1;
}

void move_ship(struct ship *ship) {
    switch (ship->direction) {
        case 1:
            ship->x++;
            break;
        case 2:
            ship->x--;
            break;
        case 3:
            ship->y--;
            break;
        case 4:
            ship->y++;
            break;
    }

    if (ship->x < LEFT_BOUND) {
        ship->direction = 2;
    } else if (ship->x > RIGHT_BOUND) {
        ship->direction = 1;
    } else if (ship->y < TOP_BOUND) {
        ship->direction = 4;
    } else if (ship->y > BOTTOM_BOUND) {
        ship->direction = 3;
    }
}

void draw_ship(struct ship *ship) {
    printf("o ");
    printf("(");
    printf("%d, %d)", ship->x, ship->y);
    printf(") ");
}

void main() {
    struct ship ship;
    initialize_ship(&ship);

    int bullet_x = RIGHT_BOUND / 2;
    int bullet_y = BOTTOM_BOUND;

    srand(time(NULL));

    while (1) {
        system("cls");
        draw_ship(&ship);

        printf("Bullet: (%d, %d)\n", bullet_x, bullet_y);

        move_ship(&ship);

        if (bullet_x == ship.x && bullet_y == ship.y) {
            printf("Game Over!");
            break;
        }

        bullet_x += BULLET_SPEED;
        if (bullet_x > RIGHT_BOUND) {
            bullet_x = LEFT_BOUND;
            bullet_y--;
        }

        sleep(0.1);
    }
}