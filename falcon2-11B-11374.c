//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ROWS 50
#define MAX_COLUMNS 50

typedef struct {
    int x;
    int y;
} point;

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int rows = MAX_ROWS;
    int columns = MAX_COLUMNS;
    int pacmanX = 25;
    int pacmanY = 25;
    int ghostX[3] = {20, 40, 60};
    int ghostY[3] = {10, 30, 50};
    int powerX = 15;
    int powerY = 15;
    int score = 0;
    int eaten = 0;

    point food[MAX_ROWS][MAX_COLUMNS];
    point pacman;
    point ghost[3];
    point power;

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLUMNS; j++) {
            food[i][j].x = rand() % columns;
            food[i][j].y = rand() % rows;
        }
    }

    for (int i = 0; i < 3; i++) {
        ghost[i].x = ghostX[i];
        ghost[i].y = ghostY[i];
    }

    power.x = powerX;
    power.y = powerY;

    pacman.x = pacmanX;
    pacman.y = pacmanY;

    while (1) {
        printf("Score: %d\n", score);
        printf("Eaten: %d\n", eaten);
        printf("Food: ");
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLUMNS; j++) {
                if (food[i][j].x == pacman.x && food[i][j].y == pacman.y) {
                    printf("*");
                } else {
                    printf("%d", food[i][j].x);
                }
            }
            printf("\n");
        }
        printf("Ghosts: ");
        for (int i = 0; i < 3; i++) {
            printf("%d ", ghost[i].x);
        }
        printf("\n");
        printf("Power: ");
        printf("%d ", power.x);
        printf("%d\n", power.y);

        printf("Pacman: ");
        printf("%d ", pacman.x);
        printf("%d\n", pacman.y);

        if (pacman.x == power.x && pacman.y == power.y) {
            eaten++;
            power.x = rand() % columns;
            power.y = rand() % rows;
        }

        if (pacman.x == ghost[0].x && pacman.y == ghost[0].y) {
            printf("You lost!\n");
            return 0;
        }

        if (pacman.x == ghost[1].x && pacman.y == ghost[1].y) {
            printf("You lost!\n");
            return 0;
        }

        if (pacman.x == ghost[2].x && pacman.y == ghost[2].y) {
            printf("You lost!\n");
            return 0;
        }

        if (pacman.x == 0 || pacman.x == columns || pacman.y == 0 || pacman.y == rows) {
            printf("You lost!\n");
            return 0;
        }

        if (pacman.x == food[pacman.y][pacman.x].x && pacman.y == food[pacman.y][pacman.x].y) {
            score++;
            eaten++;
            food[pacman.y][pacman.x].x = rand() % columns;
            food[pacman.y][pacman.x].y = rand() % rows;
        }

        if (pacman.x > columns || pacman.x < 0 || pacman.y > rows || pacman.y < 0) {
            printf("You lost!\n");
            return 0;
        }

        if (pacman.x == power.x && pacman.y == power.y) {
            power.x = rand() % columns;
            power.y = rand() % rows;
        }

        pacman.x += 1;
    }

    return 0;
}