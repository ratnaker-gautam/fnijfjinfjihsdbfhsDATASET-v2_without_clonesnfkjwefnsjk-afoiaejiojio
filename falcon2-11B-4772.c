//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 50

typedef struct {
    int x, y;
} point;

void draw_dot(int x, int y) {
    printf(". ");
}

int main(void) {
    int i, j;
    point pacman, food, ghost;
    int score = 0;

    pacman.x = 40;
    pacman.y = 25;

    food.x = rand() % WIDTH + 1;
    food.y = rand() % HEIGHT + 1;

    ghost.x = 60;
    ghost.y = 25;

    while (1) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (i == pacman.y && j == pacman.x) {
                    draw_dot(j, i);
                } else if (i == food.y && j == food.x) {
                    draw_dot(j, i);
                } else if (i == ghost.y && j == ghost.x) {
                    draw_dot(j, i);
                } else {
                    draw_dot(' ', i);
                }
            }
            printf("\n");
        }

        if (pacman.x == food.x && pacman.y == food.y) {
            score++;
        }

        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            printf("You lost!\n");
            break;
        }

        if (pacman.x < 0 || pacman.x > WIDTH - 1 || pacman.y < 0 || pacman.y > HEIGHT - 1) {
            printf("You lost!\n");
            break;
        }

        if (food.x < 0 || food.x > WIDTH - 1 || food.y < 0 || food.y > HEIGHT - 1) {
            food.x = rand() % WIDTH + 1;
            food.y = rand() % HEIGHT + 1;
        }

        if (pacman.x == ghost.x && pacman.y == ghost.y && ghost.y == 0) {
            printf("You lost!\n");
            break;
        }

        if (ghost.y > 0) {
            ghost.y--;
        } else {
            ghost.y = HEIGHT - 1;
            ghost.x = rand() % WIDTH + 1;
        }

        if (score == 10) {
            printf("You won!\n");
            break;
        }
    }

    return 0;
}