//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct PacMan {
    int x, y;
    int direction;
} PacMan;

void initializePacMan(PacMan *pacman) {
    pacman->x = MAP_SIZE / 2;
    pacman->y = MAP_SIZE - 1;
    pacman->direction = 1;
}

void movePacMan(PacMan *pacman) {
    switch (pacman->direction) {
        case 1:
            pacman->x++;
            break;
        case 2:
            pacman->y--;
            break;
        case 3:
            pacman->x--;
            break;
        case 4:
            pacman->y++;
            break;
    }
}

void drawMap(int **map, PacMan *pacman) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (map[y][x] == 1) {
                printf("#");
            } else if (x == pacman->x && y == pacman->y) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int map[MAP_SIZE][MAP_SIZE] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    PacMan pacman;
    initializePacMan(&pacman);

    while (1) {
        drawMap(map, &pacman);
        movePacMan(&pacman);
        if (map[pacman.y][pacman.x] == 0) {
            break;
        }
    }

    return 0;
}