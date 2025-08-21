//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20 // number of rows
#define COLS 50 // number of columns
#define POPULATION_DENSITY 0.5 // initial population density
#define NEIGHBOURS 8 // number of neighbours

// structure for each cell
typedef struct {
    int x, y; // position
    int population; // number of living cells in the neighbourhood
} Cell;

// function to initialize the game board
void initializeBoard(Cell board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j].population = 0;
        }
    }
}

// function to print the game board
void printBoard(Cell board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j].population == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// function to count the number of living cells in the neighbourhood
int countLivingNeighbours(Cell board[ROWS][COLS], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i + ROWS) % ROWS][(x + j + COLS) % COLS].population == 1) {
                count++;
            }
        }
    }
    return count;
}

// function to update the game board
void updateBoard(Cell board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int livingNeighbours = countLivingNeighbours(board, i, j);
            if (board[i][j].population == 1) {
                if (livingNeighbours < 2 || livingNeighbours > 3) {
                    board[i][j].population = 0;
                }
            } else {
                if (livingNeighbours == 3) {
                    board[i][j].population = 1;
                }
            }
        }
    }
}

// main function
int main() {
    srand(time(NULL));
    Cell board[ROWS][COLS];
    initializeBoard(board);

    // randomly populate the board
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 100 < POPULATION_DENSITY * 100) {
                board[i][j].population = 1;
            }
        }
    }

    int generation = 0;
    while (1) {
        printBoard(board);
        printf("Generation %d\n", generation);
        generation++;
        updateBoard(board);
        usleep(100000); // pause for 100 milliseconds
    }

    return 0;
}