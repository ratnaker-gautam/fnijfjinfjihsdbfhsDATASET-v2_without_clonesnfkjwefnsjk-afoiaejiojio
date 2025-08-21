//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
    int x, y;
    int dir;
} Pacman;

Pacman pac;

void initialize() {
    pac.x = 5;
    pac.y = 5;
    pac.dir = 0;
}

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pac.x && y == pac.y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_pacman() {
    switch (pac.dir) {
        case 0:
            pac.y--;
            break;
        case 1:
            pac.x++;
            break;
        case 2:
            pac.y++;
            break;
        case 3:
            pac.x--;
            break;
    }
}

void update() {
    move_pacman();
    draw_map();
}

int main() {
    initialize();

    // Game loop
    while (1) {
        update();

        // Pause
        sleep(0.1);
    }

    return 0;
}