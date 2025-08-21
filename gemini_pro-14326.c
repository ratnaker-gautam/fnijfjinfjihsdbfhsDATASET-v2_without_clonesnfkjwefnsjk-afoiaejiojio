//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH  28
#define MAP_HEIGHT 31

#define PACMAN_SYMBOL "@"
#define WALL_SYMBOL   "#"
#define FOOD_SYMBOL   "."
#define GHOST_SYMBOL  "G"

char map[MAP_HEIGHT][MAP_WIDTH];
int pacman_x, pacman_y;
int ghost_x, ghost_y;
int score;

void init_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
                map[y][x] = WALL_SYMBOL;
            } else {
                map[y][x] = FOOD_SYMBOL;
            }
        }
    }

    pacman_x = MAP_WIDTH / 2;
    pacman_y = MAP_HEIGHT / 2;

    ghost_x = MAP_WIDTH / 4;
    ghost_y = MAP_HEIGHT / 4;

    score = 0;
}

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                printf("%s", PACMAN_SYMBOL);
            } else if (x == ghost_x && y == ghost_y) {
                printf("%s", GHOST_SYMBOL);
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_pacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (map[new_y][new_x] != WALL_SYMBOL) {
        pacman_x = new_x;
        pacman_y = new_y;

        if (map[pacman_y][pacman_x] == FOOD_SYMBOL) {
            score++;
            map[pacman_y][pacman_x] = FOOD_SYMBOL;
        }
    }
}

void move_ghost() {
    int dx, dy;

    dx = rand() % 3 - 1;
    dy = rand() % 3 - 1;

    int new_x = ghost_x + dx;
    int new_y = ghost_y + dy;

    if (map[new_y][new_x] != WALL_SYMBOL) {
        ghost_x = new_x;
        ghost_y = new_y;

        if (new_x == pacman_x && new_y == pacman_y) {
            printf("Game over!\n");
            exit(0);
        }
    }
}

int main() {
    init_map();

    while (1) {
        draw_map();

        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w':
                move_pacman(0, -1);
                break;
            case 'a':
                move_pacman(-1, 0);
                break;
            case 's':
                move_pacman(0, 1);
                break;
            case 'd':
                move_pacman(1, 0);
                break;
            case 'q':
                exit(0);
                break;
        }

        move_ghost();
    }

    return 0;
}