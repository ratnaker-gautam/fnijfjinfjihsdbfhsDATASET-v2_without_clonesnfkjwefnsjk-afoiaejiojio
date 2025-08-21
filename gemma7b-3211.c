//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map(void) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O");
            } else if (x == 0 || x == MAP_WIDTH - 1) {
                printf("==");
            } else if (y == 0) {
                printf("||");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_pacman(void) {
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

    if (pacman.x < 0 || pacman.x >= MAP_WIDTH) {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= MAP_HEIGHT) {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main() {
    pacman.x = MAP_WIDTH / 2;
    pacman.y = MAP_HEIGHT - 1;
    pacman.direction = 0;

    draw_map();

    for (int i = 0; i < 1000; i++) {
        move_pacman();
        draw_map();
        sleep(0.1);
    }

    return 0;
}