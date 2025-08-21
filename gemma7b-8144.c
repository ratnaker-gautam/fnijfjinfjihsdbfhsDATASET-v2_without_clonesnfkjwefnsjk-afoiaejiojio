//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 2
#define PACMAN_HEIGHT 2

#define FOOD_WIDTH 2
#define FOOD_HEIGHT 2

#define BORDER_WIDTH 2

typedef struct Pacman {
    int x;
    int y;
    int dir;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

Pacman pacman;
Food food;

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O ");
            } else if (x == food.x && y == food.y) {
                printf("$ ");
            } else if (x == BORDER_WIDTH && y == 0) {
                printf("==");
            } else if (x == BORDER_WIDTH && y == MAP_HEIGHT - 1) {
                printf("==");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

void update_pacman() {
    switch (pacman.dir) {
        case 0:
            pacman.x--;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x++;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x < 0 || pacman.x >= MAP_WIDTH - PACMAN_WIDTH - 1) {
        pacman.dir = (pacman.dir + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= MAP_HEIGHT - PACMAN_HEIGHT - 1) {
        pacman.dir = (pacman.dir + 1) % 4;
    }
}

void update_food() {
    int r = rand() % MAP_WIDTH;
    int c = rand() % MAP_HEIGHT;

    if (r == food.x && c == food.y) {
        r = rand() % MAP_WIDTH;
        c = rand() % MAP_HEIGHT;
    }

    food.x = r;
    food.y = c;
}

int main() {
    time_t t = time(NULL);
    srand(t);

    pacman.x = 5;
    pacman.y = 5;
    pacman.dir = 0;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    draw_map();

    while (1) {
        update_pacman();
        update_food();
        draw_map();

        if (pacman.x == food.x && pacman.y == food.y) {
            printf("You win!\n");
            break;
        }

        sleep(0.1);
    }

    return 0;
}