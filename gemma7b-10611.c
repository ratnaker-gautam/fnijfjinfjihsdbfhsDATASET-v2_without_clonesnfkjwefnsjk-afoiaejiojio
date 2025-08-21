//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
    int x, y;
    int direction;
    int speed;
} Pacman;

Pacman pacman;

void initialize_pacman() {
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;
    pacman.speed = 5;
}

void draw_pacman() {
    for (int x = pacman.x - PACMAN_SIZE / 2; x < pacman.x + PACMAN_SIZE / 2; x++) {
        for (int y = pacman.y - PACMAN_SIZE / 2; y < pacman.y + PACMAN_SIZE / 2; y++) {
            printf("%c ", '*');
        }
    }
    printf("\n");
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

void handle_input() {
    int input = getchar();
    switch (input) {
        case 'w':
            pacman.direction = 0;
            break;
        case 'a':
            pacman.direction = 3;
            break;
        case 's':
            pacman.direction = 2;
            break;
        case 'd':
            pacman.direction = 1;
            break;
    }
}

int main() {
    initialize_pacman();
    draw_pacman();

    while (1) {
        move_pacman();
        draw_pacman();
        handle_input();

        if (pacman.x == MAP_SIZE - 1) {
            pacman.direction = 2;
        } else if (pacman.x == 0) {
            pacman.direction = 3;
        }

        if (pacman.y == 0) {
            pacman.direction = 0;
        } else if (pacman.y == MAP_SIZE - 1) {
            pacman.direction = 1;
        }

        if (rand() % 100 == 0) {
            initialize_pacman();
        }
    }

    return 0;
}