//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define RED "\e[31m"
#define GREEN "\e[32m"
#define YELLOW "\e[33m"
#define RESET "\e[0m"

typedef struct {
    int row;
    int col;
} Cell;

void initBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
        }
    }
}

void printBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j].row * MAX_COLS + board[i][j].col + 1);
        }
        printf("\n");
    }
}

int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    Cell board[MAX_ROWS][MAX_COLS];
    initBoard(board);

    int cars = 0;
    int waitingCars = 0;

    while (1) {
        system("clear");
        printBoard(board);

        if (cars == 0 && waitingCars == 0) {
            printf("\n%sNo more cars.%s\n", YELLOW, RESET);
            break;
        }

        int row, col;
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                if (board[i][j].row == 0 && board[i][j].col == 0) {
                    row = i;
                    col = j;
                    break;
                }
            }
        }

        if (row == -1 && col == -1) {
            printf("\n%sAll cells are occupied.%s\n", RED, RESET);
            continue;
        }

        if (cars == 0 && waitingCars > 0) {
            board[row][col].row = getRandomNumber(1, MAX_ROWS);
            board[row][col].col = getRandomNumber(1, MAX_COLS);
            cars++;
            waitingCars--;
        } else if (cars > 0) {
            board[row][col].row++;
            if (board[row][col].row > MAX_ROWS) {
                board[row][col].row = 1;
                board[row][col].col++;
            }

            if (board[row][col].col > MAX_COLS) {
                board[row][col].col = 1;
            }
        } else {
            waitingCars++;
        }

        usleep(100000);
    }

    return 0;
}