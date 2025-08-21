//Falcon-180B DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 21
#define MAX_COLS 10
#define NUM_MINES 10

typedef struct {
    int row;
    int col;
    char symbol;
} Cell;

void generateMines(Cell board[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    int count = 0;
    while (count < NUM_MINES) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (board[row][col].symbol!= '*') {
            board[row][col].symbol = '*';
            count++;
        }
    }
}

void printBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c ", board[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    Cell board[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].symbol = '.';
        }
    }
    generateMines(board);
    int playerRow = 0;
    int playerCol = 0;
    while (1) {
        system("clear");
        printBoard(board);
        printf("You are at (%d,%d)\n", playerRow, playerCol);
        char move;
        scanf("%c", &move);
        switch (move) {
            case 'w':
                if (playerRow > 0 && board[playerRow - 1][playerCol].symbol!= '*') {
                    playerRow--;
                }
                break;
            case's':
                if (playerRow < MAX_ROWS - 1 && board[playerRow + 1][playerCol].symbol!= '*') {
                    playerRow++;
                }
                break;
            case 'a':
                if (playerCol > 0 && board[playerRow][playerCol - 1].symbol!= '*') {
                    playerCol--;
                }
                break;
            case 'd':
                if (playerCol < MAX_COLS - 1 && board[playerRow][playerCol + 1].symbol!= '*') {
                    playerCol++;
                }
                break;
            default:
                printf("Invalid move\n");
        }
        if (board[playerRow][playerCol].symbol == '*') {
            printf("Game over. You stepped on a mine!\n");
            return 0;
        }
    }
    return 0;
}