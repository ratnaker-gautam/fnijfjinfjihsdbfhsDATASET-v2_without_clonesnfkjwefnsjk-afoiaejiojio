//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 2
#define PACMAN_HEIGHT 2

#define FOOD_WIDTH 2
#define FOOD_HEIGHT 2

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
            } else if (x == BORDER_WIDTH || x == MAP_WIDTH - BORDER_WIDTH) {
                printf("|");
            } else if (y == BORDER_WIDTH || y == MAP_HEIGHT - BORDER_WIDTH) {
                printf("|");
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
    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    draw_map();

    while (1) {
        move_pacman();
        draw_map();
        eat_food();

        if (pacman.x == food.x && pacman.y == food.y) {
            printf("You win!");
            break;
        }
    }

    return 0;
}