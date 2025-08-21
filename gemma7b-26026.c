//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map(void) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_pacman(void) {
    switch (pacman.direction) {
        case 0:
            pacman.y--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
    }
}

void main(void) {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE / 2;
    pacman.direction = 1;

    draw_map();

    while (1) {
        move_pacman();
        draw_map();

        if (pacman.x == MAP_SIZE - 1) {
            pacman.direction = 2;
        } else if (pacman.x == 0) {
            pacman.direction = 3;
        } else if (pacman.y == MAP_SIZE - 1) {
            pacman.direction = 0;
        } else if (pacman.y == 0) {
            pacman.direction = 1;
        }
    }
}