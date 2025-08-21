//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_MINES 10

char board[ROWS][COLS];
int num_mines = 0;
int num_revealed = 0;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void place_mines() {
    int i, j;
    for (i = 0; i < NUM_MINES; i++) {
        do {
            j = rand() % ROWS * COLS;
        } while (board[j / COLS][j % COLS] == '*');
        board[j / COLS][j % COLS] = '*';
        num_mines++;
    }
}

void reveal_cell(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        if (board[row][col] == '*') {
            printf("You hit a mine! Game over.\n");
            exit(1);
        } else if (board[row][col] == '.') {
            printf("Revealed an empty cell.\n");
        } else {
            printf("Revealed a cell with %d mines nearby.\n", board[row][col] - '0');
        }
        num_revealed++;
    } else {
        printf("Invalid cell.\n");
    }
}

void reveal_mines() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == '*') {
                board[i][j] = '.';
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    place_mines();
    int row, col;
    while (1) {
        printf("Enter row and column to reveal:\n");
        scanf("%d %d", &row, &col);
        reveal_cell(row, col);
        if (num_revealed == NUM_MINES + COLS * ROWS - num_mines) {
            printf("Congratulations! You won the game.\n");
            break;
        }
    }
    return 0;
}