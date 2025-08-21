//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPACE '_'

char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

int is_board_full(void) {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == EMPTY_SPACE) {
                return 0;
            }
        }
    }

    return 1;
}

int get_available_move(void) {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == EMPTY_SPACE) {
                return r * BOARD_SIZE + c;
            }
        }
    }

    return -1;
}

int main() {
    srand(time(NULL));

    char current_player = PLAYER_X;
    int game_status = 0;

    while (!game_status && !is_board_full()) {
        int move = get_available_move();

        if (move == -1) {
            game_status = 1;
        } else {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = current_player;

            current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    if (game_status) {
        printf("Draw!\n");
    } else {
        printf("Winner: %c!\n", current_player);
    }

    return 0;
}