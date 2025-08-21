//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map(int **map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (map[y][x] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_pacman(int direction) {
    switch (direction) {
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
    int map[MAP_HEIGHT][MAP_WIDTH] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                                  {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                                  {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
                              };

    pacman.x = MAP_WIDTH / 2;
    pacman.y = MAP_HEIGHT / 2;
    pacman.direction = 1;

    while (1) {
        draw_map(map);
        move_pacman(pacman.direction);
        if (map[pacman.y][pacman.x] == 0) {
            printf("You win!");
            break;
        } else if (pacman.x < 0 || pacman.x >= MAP_WIDTH || pacman.y < 0 || pacman.y >= MAP_HEIGHT) {
            printf("Game over!");
            break;
        }
    }

    return 0;
}