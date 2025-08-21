//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS]; // the game board

void initBoard() {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = (rand() % 2 == 0)? ALIVE : DEAD;
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(board[i][j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count;
    int newBoard[ROWS][COLS]; // the new game board

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            count = 0;
            if(i > 0 && board[i-1][j] == ALIVE) {
                count++;
            }
            if(i < ROWS-1 && board[i+1][j] == ALIVE) {
                count++;
            }
            if(j > 0 && board[i][j-1] == ALIVE) {
                count++;
            }
            if(j < COLS-1 && board[i][j+1] == ALIVE) {
                count++;
            }
            if(count == 3 || count == 4) {
                newBoard[i][j] = ALIVE;
            } else {
                newBoard[i][j] = DEAD;
            }
        }
    }

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    initBoard();
    int generation = 0;

    while(1) {
        printBoard();
        printf("\nPress any key to continue to the next generation (or press 'q' to quit)\n");
        char c = getchar();
        if(c == 'q') {
            break;
        }
        nextGeneration();
        generation++;
    }

    return 0;
}