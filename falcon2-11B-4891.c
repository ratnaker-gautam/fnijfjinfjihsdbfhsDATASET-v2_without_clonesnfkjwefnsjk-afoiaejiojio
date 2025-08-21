//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265

typedef struct {
    int x, y;
} Point;

void draw_point(Point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

void move_pacman(Point pacman, Point food) {
    int dx = abs(pacman.x - food.x);
    int dy = abs(pacman.y - food.y);

    if (dx > dy) {
        if (pacman.x > food.x) {
            pacman.x -= dx;
        } else {
            pacman.x += dx;
        }
    } else {
        if (pacman.y > food.y) {
            pacman.y -= dy;
        } else {
            pacman.y += dy;
        }
    }
}

int main() {
    Point pacman = {3, 3};
    Point food = {5, 5};

    srand(time(NULL));

    while (1) {
        move_pacman(pacman, food);

        if (pacman.x < 0 || pacman.x > 10 || pacman.y < 0 || pacman.y > 10) {
            printf("You lost!\n");
            break;
        }

        if (pacman.x == food.x && pacman.y == food.y) {
            printf("You ate the food!\n");
            food.x = (rand() % 10) + 1;
            food.y = (rand() % 10) + 1;
        }

        printf("Score: %d\n", pacman.x + pacman.y);
        printf("Food: (%d, %d)\n", food.x, food.y);
        printf("\n");
        sleep(1);
    }

    return 0;
}