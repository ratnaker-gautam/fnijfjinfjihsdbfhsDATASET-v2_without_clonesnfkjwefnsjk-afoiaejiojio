//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 8
#define PACMAN_HEIGHT 8

#define FOOD_WIDTH 4
#define FOOD_HEIGHT 4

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
Food food;

void initializeGame() {
    pacman.x = MAP_WIDTH / 2;
    pacman.y = MAP_HEIGHT / 2;
    pacman.direction = 0;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
}

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == food.x && y == food.y) {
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
            pacman.y--;
            break;
        case 2:
            pacman.x++;
            break;
        case 3:
            pacman.y++;
            break;
    }

    if (pacman.x < 0) {
        pacman.direction = 2;
    } else if (pacman.x >= MAP_WIDTH - 1) {
        pacman.direction = 0;
    }

    if (pacman.y < 0) {
        pacman.direction = 3;
    } else if (pacman.y >= MAP_HEIGHT - 1) {
        pacman.direction = 1;
    }
}

void checkIfFoodEaten() {
    if (pacman.x == food.x && pacman.y == food.y) {
        initializeGame();
    }
}

int main() {
    initializeGame();

    while (1) {
        drawMap();
        movePacman();
        checkIfFoodEaten();

        sleep(0.1);
    }

    return 0;
}