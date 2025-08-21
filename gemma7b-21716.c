//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
    int x, y;
    int dx, dy;
    int speed;
} Pacman;

Pacman pacman;

void draw_map(void) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (x % 2 == 0 && y % 2 == 0) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_pacman(void) {
    pacman.x += pacman.dx * pacman.speed;
    pacman.y += pacman.dy * pacman.speed;

    if (pacman.x >= MAP_SIZE - 1) {
        pacman.dx = -1;
    } else if (pacman.x <= 0) {
        pacman.dx = 1;
    }

    if (pacman.y >= MAP_SIZE - 1) {
        pacman.dy = -1;
    } else if (pacman.y <= 0) {
        pacman.dy = 1;
    }
}

int main(void) {
    pacman.x = 5;
    pacman.y = 5;
    pacman.dx = 1;
    pacman.dy = 1;
    pacman.speed = 2;

    while (1) {
        draw_map();
        move_pacman();
        sleep(0.1);
    }

    return 0;
}