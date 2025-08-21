//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROW 50
#define MAX_COL 50

typedef struct {
    int live;
} Cell;

int main(int argc, char *argv[]) {
    // Set up the board
    int board[MAX_ROW][MAX_COL] = {0};
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            board[i][j] = 0;
        }
    }

    // Seed the board with some cells
    for (int i = 1; i < MAX_ROW - 1; i++) {
        for (int j = 1; j < MAX_COL - 1; j++) {
            board[i][j] = 1;
        }
    }

    // Print the initial board
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("Generation 0\n");

    // Set up the next generation
    Cell nextGen[MAX_ROW][MAX_COL];
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            nextGen[i][j].live = 0;
        }
    }

    // Update the next generation based on the current generation
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            if (i == 0 || j == 0 || i == MAX_ROW - 1 || j == MAX_COL - 1) {
                nextGen[i][j].live = board[i][j];
            } else {
                int numLiveNeighbors = 0;
                if (board[i - 1][j - 1] == 1) numLiveNeighbors++;
                if (board[i - 1][j] == 1) numLiveNeighbors++;
                if (board[i - 1][j + 1] == 1) numLiveNeighbors++;
                if (board[i][j - 1] == 1) numLiveNeighbors++;
                if (board[i][j + 1] == 1) numLiveNeighbors++;
                if (board[i + 1][j - 1] == 1) numLiveNeighbors++;
                if (board[i + 1][j] == 1) numLiveNeighbors++;
                if (board[i + 1][j + 1] == 1) numLiveNeighbors++;

                if (numLiveNeighbors == 3) nextGen[i][j].live = 1;
                else if (numLiveNeighbors == 2) nextGen[i][j].live = 0;
                else nextGen[i][j].live = board[i][j];
            }
        }
    }

    // Print the next generation
    printf("Generation 1\n");
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            printf("%d ", nextGen[i][j].live);
        }
        printf("\n");
    }

    // Repeat the process for a few generations
    for (int i = 2; i < 100; i++) {
        // Update the current generation to be the next generation
        for (int i = 0; i < MAX_ROW; i++) {
            for (int j = 0; j < MAX_COL; j++) {
                board[i][j] = nextGen[i][j].live;
            }
        }

        // Update the next generation based on the current generation
        for (int i = 0; i < MAX_ROW; i++) {
            for (int j = 0; j < MAX_COL; j++) {
                nextGen[i][j].live = 0;
            }
        }

        for (int i = 0; i < MAX_ROW; i++) {
            for (int j = 0; j < MAX_COL; j++) {
                if (i == 0 || j == 0 || i == MAX_ROW - 1 || j == MAX_COL - 1) {
                    nextGen[i][j].live = board[i][j];
                } else {
                    int numLiveNeighbors = 0;
                    if (board[i - 1][j - 1] == 1) numLiveNeighbors++;
                    if (board[i - 1][j] == 1) numLiveNeighbors++;
                    if (board[i - 1][j + 1] == 1) numLiveNeighbors++;
                    if (board[i][j - 1] == 1) numLiveNeighbors++;
                    if (board[i][j + 1] == 1) numLiveNeighbors++;
                    if (board[i + 1][j - 1] == 1) numLiveNeighbors++;
                    if (board[i + 1][j] == 1) numLiveNeighbors++;
                    if (board[i + 1][j + 1] == 1) numLiveNeighbors++;

                    if (numLiveNeighbors == 3) nextGen[i][j].live = 1;
                    else if (numLiveNeighbors == 2) nextGen[i][j].live = 0;
                    else nextGen[i][j].live = board[i][j];
                }
            }
        }

        // Print the next generation
        printf("Generation %d\n", i);
        for (int i = 0; i < MAX_ROW; i++) {
            for (int j = 0; j < MAX_COL; j++) {
                printf("%d ", nextGen[i][j].live);
            }
            printf("\n");
        }
    }

    return 0;
}