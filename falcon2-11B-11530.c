//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y, dx, dy, score, food;
} Pacman;

typedef struct {
    int x, y;
} Food;

typedef struct {
    int x, y;
} Ghost;

int main() {
    Pacman pman = {0, 0, 0, 0, 0, 0};
    Food food = {0, 0};
    Ghost ghost = {0, 0};

    srand(time(NULL));

    while (1) {
        printf("\n%d\n", pman.score);

        if (pman.x == food.x && pman.y == food.y) {
            printf("I am shocked!!! %d food eaten\n", pman.food);
            pman.food++;
            pman.x = (rand() % 20) + 1;
            pman.y = (rand() % 20) + 1;
            food.x = (rand() % 20) + 1;
            food.y = (rand() % 20) + 1;
        }

        if (pman.x == ghost.x && pman.y == ghost.y) {
            printf("I am shocked!!! %d ghost eaten\n", pman.food);
            pman.food++;
            pman.x = (rand() % 20) + 1;
            pman.y = (rand() % 20) + 1;
            ghost.x = (rand() % 20) + 1;
            ghost.y = (rand() % 20) + 1;
        }

        if (pman.x < 0 || pman.x > 19 || pman.y < 0 || pman.y > 19) {
            printf("I am shocked!!! %d game over\n", pman.food);
            break;
        }

        if (pman.x == 19 && pman.y == 19) {
            printf("I am shocked!!! %d game over\n", pman.food);
            break;
        }

        printf("%d %d\n", pman.x, pman.y);
        printf("%d %d\n", food.x, food.y);
        printf("%d %d\n", ghost.x, ghost.y);
    }

    return 0;
}