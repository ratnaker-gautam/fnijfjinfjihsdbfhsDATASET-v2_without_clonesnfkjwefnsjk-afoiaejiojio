//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 10
#define PACMAN_HEIGHT 10

#define FOOD_WIDTH 10
#define FOOD_HEIGHT 10

#define BORDER_WIDTH 1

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

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == food.x && y == food.y) {
                printf("F");
            } else if (x == BORDER_WIDTH && y == 0) {
                printf("W");
            } else if (x == BORDER_WIDTH && y == MAP_HEIGHT - 1) {
                printf("W");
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
    } else if (pacman.y < 0) {
        pacman.direction = 3;
    } else if (pacman.y >= MAP_HEIGHT - 1) {
        pacman.direction = 2;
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

    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    while (1) {
        draw_map();
        move_pacman();
        eat_food();

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}