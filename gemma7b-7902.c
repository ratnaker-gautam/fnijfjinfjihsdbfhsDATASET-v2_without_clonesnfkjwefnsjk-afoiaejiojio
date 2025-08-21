//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define PACMAN_SIZE 5
#define FOOD_SIZE 2

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

Pacman pacman;
Food food;

void initialize() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT - 1;
    pacman.direction = 0;

    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
}

void draw() {
    // Draw the map
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O");
            } else if (x == food.x && y == food.y) {
                printf("F");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    // Draw the pacman
    switch (pacman.direction) {
        case 0:
            printf("↑");
            break;
        case 1:
            printf("→");
            break;
        case 2:
            printf("↓");
            break;
        case 3:
            printf("←");
            break;
    }
    printf("\n");
}

void move() {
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

    if (pacman.x < 0 || pacman.x >= WIDTH) {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= HEIGHT) {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main() {
    initialize();

    while (1) {
        draw();
        move();
        sleep(0.1);
    }

    return 0;
}