//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5

#define FOOD_SIZE 2

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

typedef struct Food {
    int x, y;
} Food;

Pacman pacman;
Food food;

void draw_map() {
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

void move_pacman() {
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
}

void eat_food() {
    if (pacman.x == food.x && pacman.y == food.y) {
        food.x = rand() % MAP_WIDTH;
        food.y = rand() % MAP_HEIGHT;
    }
}

int main() {
    srand(time(NULL));

    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 0;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    while (1) {
        draw_map();
        move_pacman();
        eat_food();
    }

    return 0;
}