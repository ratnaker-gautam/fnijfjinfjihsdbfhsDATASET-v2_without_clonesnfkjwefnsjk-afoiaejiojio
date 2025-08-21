//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 20

int board[BOARD_SIZE][BOARD_SIZE];
int startX = 0;
int startY = 0;
int endX = BOARD_SIZE - 1;
int endY = BOARD_SIZE - 1;
int steps = 0;

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return (x >= 0 && y >= 0 && x < BOARD_SIZE && y < BOARD_SIZE);
}

bool checkGoal(int x, int y) {
    return (x == endX && y == endY);
}

bool checkNeighbors(int x, int y) {
    int neighbors[8];
    int i, j;
    for (i = -1; i < 2; i++) {
        for (j = -1; j < 2; j++) {
            if (i!= 0 || j!= 0) {
                neighbors[i + j] = isValid(x + i, y + j);
            }
        }
    }

    for (i = 0; i < 8; i++) {
        if (neighbors[i]) {
            if (board[x + i][y] == 1) {
                return false;
            }
        }
    }

    return true;
}

void dijkstra(int x, int y) {
    int minDist[BOARD_SIZE * BOARD_SIZE];
    bool visited[BOARD_SIZE * BOARD_SIZE];
    int start = 0;
    int end = BOARD_SIZE * BOARD_SIZE - 1;
    int i, j;

    for (i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        minDist[i] = 1000000;
        visited[i] = false;
    }

    minDist[start] = 0;

    while (start!= end) {
        int current = -1;
        int currentDist = -1;
        for (i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
            if (!visited[i] && minDist[i] < currentDist) {
                currentDist = minDist[i];
                current = i;
            }
        }

        visited[current] = true;

        for (i = 0; i < 8; i++) {
            if (checkNeighbors(current / BOARD_SIZE, current % BOARD_SIZE)) {
                int next = current / BOARD_SIZE + i / BOARD_SIZE;
                int nextY = current % BOARD_SIZE + i % BOARD_SIZE;
                int nextDist = minDist[current] + 1;

                if (minDist[next] > nextDist) {
                    minDist[next] = nextDist;
                }
            }
        }
    }

    steps = minDist[end];
}

int main() {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    board[startX][startY] = 1;
    board[endX][endY] = 1;

    dijkstra(startX, startY);

    printf("Path length: %d\n", steps);
    printf("Path:\n");
    dijkstra(startX, startY);
    printBoard();

    return 0;
}