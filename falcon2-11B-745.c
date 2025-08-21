//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PERCENT_OCCUPIED 50

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int occupied;
    Point start;
    Point end;
} Edge;

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    srand(time(NULL));

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Calculate the number of occupied sites
    int numOccupied = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                numOccupied++;
            }
        }
    }

    // Find the shortest path between occupied sites
    Edge shortestEdge;
    int minDistance = BOARD_SIZE * BOARD_SIZE;
    Point start = {rand() % BOARD_SIZE, rand() % BOARD_SIZE};
    Point end = {rand() % BOARD_SIZE, rand() % BOARD_SIZE};

    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        Edge currentEdge = {0, {rand() % BOARD_SIZE, rand() % BOARD_SIZE}, {rand() % BOARD_SIZE, rand() % BOARD_SIZE}};

        if (currentEdge.occupied == 0) {
            continue;
        }

        int distance = abs(currentEdge.start.x - currentEdge.end.x) + abs(currentEdge.start.y - currentEdge.end.y);
        if (distance < minDistance) {
            minDistance = distance;
            shortestEdge = currentEdge;
        }
    }

    printf("Shortest path found: %d\n", minDistance);

    // Percolation simulation
    int numConnected = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                if (numConnected == 0) {
                    board[i][j] = 2;
                    numConnected++;
                } else {
                    if (numConnected == 1) {
                        board[i][j] = 3;
                        numConnected = 0;
                    } else {
                        board[i][j] = 0;
                        numConnected = 0;
                    }
                }
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Clean up
    free(board);

    return 0;
}