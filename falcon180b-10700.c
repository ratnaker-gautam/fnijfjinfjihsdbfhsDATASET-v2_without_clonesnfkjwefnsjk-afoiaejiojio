//Falcon-180B DATASET v1.0 Category: Table Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 3
#define NUM_COLS 3
#define NUM_EMPTY_SPACES (NUM_ROWS * NUM_COLS) - 1

void print_board(char board[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[NUM_ROWS][NUM_COLS], int row, int col) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS && board[row][col] == '-') {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[NUM_ROWS][NUM_COLS];
    int player = 1;
    int empty_spaces = NUM_EMPTY_SPACES;

    while (empty_spaces > 0) {
        int i, j;
        for (i = 0; i < NUM_ROWS; i++) {
            for (j = 0; j < NUM_COLS; j++) {
                if (is_valid_move(board, i, j)) {
                    board[i][j] = (player == 1)? 'X' : 'O';
                    empty_spaces--;
                    if (empty_spaces == 0) {
                        printf("Game over! Player %d wins!\n", player);
                        break;
                    }
                    player = (player == 1)? 2 : 1;
                }
            }
        }
        print_board(board);
    }

    return 0;
}