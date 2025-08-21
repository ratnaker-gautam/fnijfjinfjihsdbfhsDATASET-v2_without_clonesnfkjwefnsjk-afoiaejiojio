//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct Pacman {
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map(int **map, Pacman pacman) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (map[y][x] == 1) {
                printf("#");
            } else if (pacman.x == x && pacman.y == y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_pacman(Pacman pacman) {
    switch (pacman.direction) {
        case LEFT:
            pacman.x--;
            break;
        case RIGHT:
            pacman.x++;
            break;
        case UP:
            pacman.y--;
            break;
        case DOWN:
            pacman.y++;
            break;
    }
}

int main() {
    int map[MAP_HEIGHT][MAP_WIDTH] = {{1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = RIGHT;

    while (1) {
        draw_map(map, pacman);
        move_pacman(pacman);

        if (map[pacman.y][pacman.x] == 0) {
            printf("You won!");
            break;
        }

        if (pacman.x == -1 || pacman.x == MAP_WIDTH - 1) {
            pacman.direction = UP;
        }

        if (pacman.y == -1) {
            pacman.direction = RIGHT;
        }

        if (pacman.y == MAP_HEIGHT - 1) {
            pacman.direction = LEFT;
        }
    }

    return 0;
}