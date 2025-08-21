//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;
int food_x;
int food_y;

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == food_x && y == food_y) {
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

    if (pacman.x >= MAP_WIDTH - 1) {
        pacman.direction = 2;
    } else if (pacman.x <= 0) {
        pacman.direction = 0;
    }

    if (pacman.y >= MAP_HEIGHT - 1) {
        pacman.direction = 3;
    } else if (pacman.y <= 0) {
        pacman.direction = 1;
    }
}

void eat_food() {
    if (pacman.x == food_x && pacman.y == food_y) {
        food_x = rand() % MAP_WIDTH;
        food_y = rand() % MAP_HEIGHT;
    }
}

int main() {
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 0;

    food_x = rand() % MAP_WIDTH;
    food_y = rand() % MAP_HEIGHT;

    while (1) {
        draw_map();
        move_pacman();
        eat_food();

        sleep(0.1);
    }

    return 0;
}