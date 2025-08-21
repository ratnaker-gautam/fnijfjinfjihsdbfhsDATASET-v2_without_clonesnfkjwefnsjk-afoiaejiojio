//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (x == 0 || x == MAP_SIZE - 1) {
                printf("|| ");
            } else if (y == 0) {
                printf("|| ");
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
}

int main() {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;

    draw_map();

    for (int i = 0; i < 1000; i++) {
        move_pacman();
        draw_map();
    }

    return 0;
}