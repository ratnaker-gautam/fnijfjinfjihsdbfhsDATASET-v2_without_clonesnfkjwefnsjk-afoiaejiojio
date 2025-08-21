//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define SHIP_SIZE 5

typedef struct Ship {
    int x;
    int y;
    int direction;
    int health;
} Ship;

void initialize_ship(Ship *ship) {
    ship->x = rand() % GRID_SIZE;
    ship->y = rand() % GRID_SIZE;
    ship->direction = rand() % 2;
    ship->health = SHIP_SIZE;
}

void move_ship(Ship *ship) {
    switch (ship->direction) {
        case 0:
            ship->x++;
            break;
        case 1:
            ship->x--;
            break;
        case 2:
            ship->y++;
            break;
        case 3:
            ship->y--;
            break;
    }
}

void draw_ship(Ship *ship) {
    printf("(");
    for (int i = ship->x - SHIP_SIZE / 2; i < ship->x + SHIP_SIZE / 2; i++) {
        printf("%c ", '-');
    }
    printf(")\n");
    printf("(");
    for (int i = ship->y - SHIP_SIZE / 2; i < ship->y + SHIP_SIZE / 2; i++) {
        printf("%c ", '-');
    }
    printf(")\n");
}

int main() {
    srand(time(NULL));

    Ship ship;
    initialize_ship(&ship);

    draw_ship(&ship);

    move_ship(&ship);

    draw_ship(&ship);

    return 0;
}