//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 9
#define SIZE (N * N)

int board[N][N];
int solution[N][N];
bool visited[N][N];
int emptyRow, emptyCol;

void printBoard(int **board) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValid(int row, int col, int num) {
    int i;
    for (i = 0; i < N; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    int boxRow = row - row % 3, boxCol = col - col % 3;
    for (i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solveSudoku(int **board) {
    int i, j, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                emptyRow = i;
                emptyCol = j;
                break;
            }
        }
        if (emptyRow != -1) {
            break;
        }
    }

    if (i == N * N) {
        return true;
    }

    for (num = 1; num <= N; num++) {
        if (isValid(emptyRow, emptyCol, num)) {
            board[emptyRow][emptyCol] = num;
            if (solveSudoku(board)) {
                return true;
            }
            board[emptyRow][emptyCol] = 0;
        }
    }

    return false;
}

int main() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = rand() % (N + 1);
            solution[i][j] = board[i][j];
            visited[i][j] = false;
        }
    }

    printBoard((int **)board);
    printf("\n");

    solveSudoku((int **)board);
    printf("\nSolution:\n");
    printBoard((int **)solution);

    return 0;
}