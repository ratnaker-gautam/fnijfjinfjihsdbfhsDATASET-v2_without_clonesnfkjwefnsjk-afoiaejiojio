//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Pacman;

typedef struct {
    int x;
    int y;
} Ghost;

typedef struct {
    int x;
    int y;
    int size;
} Dot;

int main(void) {
    srand(time(NULL));

    Pacman pacman = {0, 0};
    Ghost ghost1 = {10, 10};
    Ghost ghost2 = {10, 20};
    Ghost ghost3 = {20, 10};
    Ghost ghost4 = {20, 20};

    Dot dot1 = {rand() % 30, rand() % 30};
    Dot dot2 = {rand() % 30, rand() % 30};

    int score = 0;

    while (1) {
        printf("Score: %d\n", score);

        if (pacman.x == ghost1.x && pacman.y == ghost1.y) {
            ghost1.x = rand() % 30;
            ghost1.y = rand() % 30;
        }

        if (pacman.x == ghost2.x && pacman.y == ghost2.y) {
            ghost2.x = rand() % 30;
            ghost2.y = rand() % 30;
        }

        if (pacman.x == ghost3.x && pacman.y == ghost3.y) {
            ghost3.x = rand() % 30;
            ghost3.y = rand() % 30;
        }

        if (pacman.x == ghost4.x && pacman.y == ghost4.y) {
            ghost4.x = rand() % 30;
            ghost4.y = rand() % 30;
        }

        if (pacman.x == dot1.x && pacman.y == dot1.y) {
            score++;
            dot1.x = rand() % 30;
            dot1.y = rand() % 30;
        }

        if (pacman.x == dot2.x && pacman.y == dot2.y) {
            score++;
            dot2.x = rand() % 30;
            dot2.y = rand() % 30;
        }

        printf("Pacman at (%d, %d)\n", pacman.x, pacman.y);
        printf("Ghost1 at (%d, %d)\n", ghost1.x, ghost1.y);
        printf("Ghost2 at (%d, %d)\n", ghost2.x, ghost2.y);
        printf("Ghost3 at (%d, %d)\n", ghost3.x, ghost3.y);
        printf("Ghost4 at (%d, %d)\n", ghost4.x, ghost4.y);
        printf("Dot1 at (%d, %d)\n", dot1.x, dot1.y);
        printf("Dot2 at (%d, %d)\n", dot2.x, dot2.y);

        printf("\n");

        if (score >= 5) {
            printf("You win!\n");
            break;
        }

        if (pacman.x < 0 || pacman.x > 29 || pacman.y < 0 || pacman.y > 29) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}