//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PAC_MAN_SIZE 5
#define PAC_MAN_SPEED 3

#define FOOD_SIZE 3
#define FOOD_AMOUNT 50

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

Pacman pacman;
Food food[FOOD_AMOUNT];

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (food[0].x == x && food[0].y == y) {
                printf("F");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y--;
            break;
        case 3:
            pacman.y++;
            break;
    }

    if (pacman.x < 0) {
        pacman.direction = 1;
    } else if (pacman.x >= MAP_WIDTH - 1) {
        pacman.direction = 0;
    }

    if (pacman.y < 0) {
        pacman.direction = 3;
    } else if (pacman.y >= MAP_HEIGHT - 1) {
        pacman.direction = 2;
    }
}

void placeFood() {
    int placed = 0;
    while (placed < FOOD_AMOUNT) {
        food[placed].x = rand() % MAP_WIDTH;
        food[placed].y = rand() % MAP_HEIGHT;

        for (int i = 0; i < placed; i++) {
            if (food[placed].x == food[i].x && food[placed].y == food[i].y) {
                placed--;
            }
        }

        placed++;
    }
}

int main() {
    srand(time(NULL));

    pacman.x = 10;
    pacman.y = 10;
    pacman.direction = 0;

    placeFood();

    while (1) {
        drawMap();
        movePacman();

        if (pacman.x == food[0].x && pacman.y == food[0].y) {
            food[0].x = -1;
            food[0].y = -1;
            placeFood();
        }

        sleep(0.05);
    }

    return 0;
}