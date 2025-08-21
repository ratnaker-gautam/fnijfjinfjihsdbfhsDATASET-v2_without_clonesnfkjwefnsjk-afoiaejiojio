//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 10
#define PACMAN_HEIGHT 10

#define FOOD_WIDTH 5
#define FOOD_HEIGHT 5

#define BORDER_WIDTH 1

typedef struct Pacman {
    int x;
    int y;
    int direction;
    int speed;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

Pacman pacman;
Food food;

void initialize() {
    pacman.x = MAP_WIDTH / 2;
    pacman.y = MAP_HEIGHT - 1;
    pacman.direction = 0;
    pacman.speed = 5;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
}

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == food.x && y == food.y) {
                printf("F");
            } else if (x == BORDER_WIDTH || x == MAP_WIDTH - BORDER_WIDTH) {
                printf("=");
            } else if (y == BORDER_WIDTH) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_pacman() {
    switch (pacman.direction) {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y--;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y++;
            break;
    }

    if (pacman.x < 0 || pacman.x >= MAP_WIDTH) {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= MAP_HEIGHT) {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

void eat_food() {
    if (pacman.x == food.x && pacman.y == food.y) {
        initialize();
    }
}

int main() {
    initialize();

    while (1) {
        draw_map();
        update_pacman();
        eat_food();
        sleep(0.1);
    }

    return 0;
}