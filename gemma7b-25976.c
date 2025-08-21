//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5
#define FOOD_SIZE 5

typedef struct Pacman {
    int x, y;
    int direction;
    int speed;
} Pacman;

typedef struct Food {
    int x, y;
} Food;

Pacman pacman;
Food food;

void initialize() {
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 0;
    pacman.speed = 1;

    food.x = rand() % MAP_SIZE;
    food.y = rand() % MAP_SIZE;
}

void movePacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x >= MAP_SIZE - PACMAN_SIZE || pacman.x < 0) {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y >= MAP_SIZE - PACMAN_SIZE || pacman.y < 0) {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

void drawMap() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (x == food.x && y == food.y) {
                printf("$ ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        movePacman();
        drawMap();

        if (pacman.x == food.x && pacman.y == food.y) {
            initialize();
        }

        sleep(0.1);
    }

    return 0;
}