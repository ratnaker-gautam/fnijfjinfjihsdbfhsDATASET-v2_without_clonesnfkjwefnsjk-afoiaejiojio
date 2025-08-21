//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5
#define FOOD_SIZE 3

typedef struct Pacman {
    int x, y;
    int dx, dy;
    int speed;
    int eatenFood;
} Pacman;

typedef struct Food {
    int x, y;
    int eaten;
} Food;

Pacman pacman;
Food food[FOOD_SIZE];

void initializeGame() {
    pacman.x = 10;
    pacman.y = 10;
    pacman.dx = 1;
    pacman.dy = 0;
    pacman.speed = 5;
    pacman.eatenFood = 0;

    for (int i = 0; i < FOOD_SIZE; i++) {
        food[i].x = rand() % MAP_SIZE;
        food[i].y = rand() % MAP_SIZE;
        food[i].eaten = 0;
    }
}

void drawMap() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O");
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
    pacman.x += pacman.dx * pacman.speed;
    pacman.y += pacman.dy * pacman.speed;

    if (pacman.x >= MAP_SIZE - PAC_MAN_SIZE || pacman.x < 0) {
        pacman.dx *= -1;
    }

    if (pacman.y >= MAP_SIZE - PAC_MAN_SIZE || pacman.y < 0) {
        pacman.dy *= -1;
    }
}

void eatFood() {
    for (int i = 0; i < FOOD_SIZE; i++) {
        if (pacman.x == food[i].x && pacman.y == food[i].y && !food[i].eaten) {
            food[i].eaten = 1;
            pacman.eatenFood++;
        }
    }
}

int main() {
    initializeGame();

    while (!pacman.eatenFood) {
        drawMap();
        movePacman();
        eatFood();
        sleep(0.1);
    }

    drawMap();
    printf("GAME OVER!");

    return 0;
}