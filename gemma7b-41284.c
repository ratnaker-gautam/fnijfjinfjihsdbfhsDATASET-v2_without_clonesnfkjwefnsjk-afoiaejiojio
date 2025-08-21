//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: puzzling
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

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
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

void move_pacman() {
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

int main() {
    pacman.x = MAP_WIDTH / 2;
    pacman.y = MAP_HEIGHT / 2;
    pacman.direction = 1;

    time_t t;
    srand(time(NULL));

    while (1) {
        draw_map();
        move_pacman();

        t = time(NULL);
        while (time(NULL) - t < 0.1) {}

        if (pacman.x == MAP_WIDTH - 1 || pacman.x == 0) {
            pacman.direction *= -1;
        }
        if (pacman.y == MAP_HEIGHT - 1 || pacman.y == 0) {
            pacman.direction *= -1;
        }
    }

    return 0;
}