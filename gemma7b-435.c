//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

#define PACMAN_WIDTH 5
#define PACMAN_HEIGHT 5

#define FOOD_WIDTH 5
#define FOOD_HEIGHT 5

#define WALL_WIDTH 3
#define WALL_HEIGHT 3

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int pacman[PACMAN_HEIGHT][PACMAN_WIDTH] = {
    {0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0}
};

int food[FOOD_HEIGHT][FOOD_WIDTH] = {
    {0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 0, 1, 0},
    {0, 0, 0, 0, 1}
};

int wall[WALL_HEIGHT][WALL_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 0, 0, 0, 1}
};

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (map[y][x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
            }
        }
        printf("\n");
    }
}

void draw_pacman() {
    for (int y = 0; y < PACMAN_HEIGHT; y++) {
        for (int x = 0; x < PACMAN_WIDTH; x++) {
            switch (pacman[y][x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("o");
                    break;
            }
        }
        printf("\n");
    }
}

void draw_food() {
    for (int y = 0; y < FOOD_HEIGHT; y++) {
        for (int x = 0; x < FOOD_WIDTH; x++) {
            switch (food[y][x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("$");
                    break;
            }
        }
        printf("\n");
    }
}

void draw_wall() {
    for (int y = 0; y < WALL_HEIGHT; y++) {
        for (int x = 0; x < WALL_WIDTH; x++) {
            switch (wall[y][x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    draw_map();
    draw_pacman();
    draw_food();
    draw_wall();

    return 0;
}