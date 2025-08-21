//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (rand() % 2 == 0) {
                printf("* ");
            } else {
                printf(". ");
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

    if (pacman.x >= MAP_SIZE - PACMAN_SIZE || pacman.x < 0) {
        pacman.direction ^= 2;
    }

    if (pacman.y >= MAP_SIZE - PACMAN_SIZE || pacman.y < 0) {
        pacman.direction ^= 1;
    }
}

int main() {
    srand(time(NULL));

    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE / 2;
    pacman.direction = 0;

    draw_map();

    while (1) {
        move_pacman();
        draw_map();

        if (rand() % 100 == 0) {
            break;
        }
    }

    printf("GAME OVER!\n");

    return 0;
}