//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 2
#define PACMAN_HEIGHT 2

#define FOOD_WIDTH 2
#define FOOD_HEIGHT 2

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

#define BORDER_WIDTH 1

typedef struct Pacman {
    int x;
    int y;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

typedef struct Bullet {
    int x;
    int y;
} Bullet;

Pacman pacman;
Food food;
Bullet bullet;

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else if (x == food.x && y == food.y) {
                printf("F");
            } else if (x == bullet.x && y == bullet.y) {
                printf("B");
            } else if (x == BORDER_WIDTH && y == BORDER_WIDTH) {
                printf("!");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void movePacman(int direction) {
    switch (direction) {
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

void eatFood() {
    if (pacman.x == food.x && pacman.y == food.y) {
        food.x = rand() % MAP_WIDTH;
        food.y = rand() % MAP_HEIGHT;
    }
}

void shootBullet() {
    bullet.x = pacman.x;
    bullet.y = pacman.y;
    bullet.x++;
}

int main() {
    srand(time(NULL));

    pacman.x = 10;
    pacman.y = 10;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    bullet.x = -1;
    bullet.y = -1;

    int direction = 0;

    while (1) {
        drawMap();

        switch (direction) {
            case 0:
                movePacman(direction);
                eatFood();
                break;
            case 1:
                movePacman(direction);
                eatFood();
                break;
            case 2:
                movePacman(direction);
                eatFood();
                break;
            case 3:
                movePacman(direction);
                eatFood();
                break;
            case 4:
                shootBullet();
                break;
        }

        if (pacman.x == food.x && pacman.y == food.y) {
            printf("You win!");
            break;
        }

        if (bullet.x == pacman.x && bullet.y == pacman.y) {
            printf("Game over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}