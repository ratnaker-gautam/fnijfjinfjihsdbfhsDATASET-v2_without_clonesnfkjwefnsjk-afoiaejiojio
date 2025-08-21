//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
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

Ship ships[SHIP_SIZE];

void initializeShips() {
    for (int i = 0; i < SHIP_SIZE; i++) {
        ships[i].x = rand() % GRID_SIZE;
        ships[i].y = rand() % GRID_SIZE;
        ships[i].direction = rand() % 2;
        ships[i].health = 3;
    }
}

void drawGrid() {
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int isShip = 0;
            for (int i = 0; i < SHIP_SIZE; i++) {
                if (ships[i].x == x && ships[i].y == y) {
                    isShip = 1;
                }
            }
            if (isShip) {
                printf("S ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveShips() {
    for (int i = 0; i < SHIP_SIZE; i++) {
        switch (ships[i].direction) {
            case 0:
                ships[i].x++;
                break;
            case 1:
                ships[i].x--;
                break;
            case 2:
                ships[i].y++;
                break;
            case 3:
                ships[i].y--;
                break;
        }
    }
}

int main() {
    initializeShips();
    drawGrid();
    moveShips();
    drawGrid();
    return 0;
}