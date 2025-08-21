//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define SHIP_SIZE 5

typedef struct Ship {
    int x;
    int y;
    int direction;
    int health;
} Ship;

void initialize_ship(Ship *ship) {
    ship->x = rand() % MAX_SIZE;
    ship->y = rand() % MAX_SIZE;
    ship->direction = rand() % 4;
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

int main() {
    srand(time(NULL));

    Ship ship;
    initialize_ship(&ship);

    move_ship(&ship);

    printf("The ship is at (%d, %d)\n", ship.x, ship.y);

    return 0;
}