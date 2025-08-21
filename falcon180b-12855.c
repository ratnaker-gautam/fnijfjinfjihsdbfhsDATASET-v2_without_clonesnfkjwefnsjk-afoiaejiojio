//Falcon-180B DATASET v1.0 Category: Table Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define BOARD_EMPTY '.'
#define BOARD_X 'X'
#define BOARD_O 'O'

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE] = {BOARD_EMPTY};
    int players = 2;
    int current_player = 1;
    int moves = 0;

    while (moves < BOARD_SIZE * BOARD_SIZE) {
        print_board(board);
        printf("Player %d's turn (X or O): ", current_player);
        char move;
        scanf(" %c", &move);

        int row, col;
        for (row = 0; row < BOARD_SIZE; row++) {
            for (col = 0; col < BOARD_SIZE; col++) {
                if (board[row][col] == BOARD_EMPTY) {
                    board[row][col] = (move == 'X'? BOARD_X : BOARD_O);
                    moves++;
                    break;
                }
            }
            if (moves >= BOARD_SIZE * BOARD_SIZE) {
                break;
            }
        }

        if (moves >= BOARD_SIZE * BOARD_SIZE) {
            printf("Tie game!\n");
            break;
        }

        current_player = (current_player == 1? 2 : 1);
    }

    return 0;
}