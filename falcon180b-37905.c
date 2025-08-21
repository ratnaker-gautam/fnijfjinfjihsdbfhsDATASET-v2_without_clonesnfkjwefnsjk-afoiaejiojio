//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

char grid[SIZE][SIZE];
int playerX, playerY, score = 0;

void generateMaze() {
    int x, y;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            grid[x][y] = rand() % 2? '.' : '#';
        }
    }
    grid[0][0] = '.';
    grid[SIZE - 1][SIZE - 1] = 'E';
}

void printMaze() {
    int x, y;
    for (y = 0; y < SIZE; y++) {
        for (x = 0; x < SIZE; x++) {
            printf("%c", grid[x][y]);
        }
        printf("\n");
    }
}

int move(int dx, int dy) {
    int nx, ny;
    nx = playerX + dx;
    ny = playerY + dy;
    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny]!= '#') {
        playerX = nx;
        playerY = ny;
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();

    while (1) {
        printf("Score: %d\n", score);
        system("clear");
        printMaze();
        if (move(0, 1)) {
            score++;
        } else if (move(0, -1)) {
            score++;
        } else if (move(1, 0)) {
            score++;
        } else if (move(-1, 0)) {
            score++;
        } else {
            break;
        }
    }

    return 0;
}