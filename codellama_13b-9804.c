//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY}
};

void print_board(void) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_X) {
                printf("X");
            } else if (board[i][j] == PLAYER_O) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int get_random_move(void) {
    int x, y;
    do {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
    } while (board[x][y] != EMPTY);
    return x * BOARD_SIZE + y;
}

void make_move(int player, int x, int y) {
    board[x][y] = player;
}

int check_win(void) {
    int i, j, k;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                continue;
            }
            for (k = 0; k < BOARD_SIZE; k++) {
                if (board[i][k] != board[i][j]) {
                    break;
                }
                if (k == BOARD_SIZE - 1) {
                    return board[i][j];
                }
            }
            for (k = 0; k < BOARD_SIZE; k++) {
                if (board[k][j] != board[i][j]) {
                    break;
                }
                if (k == BOARD_SIZE - 1) {
                    return board[i][j];
                }
            }
        }
    }
    return EMPTY;
}

int main(void) {
    int x, y, player;
    srand(time(NULL));
    while (1) {
        print_board();
        player = (rand() % 2 == 0) ? PLAYER_X : PLAYER_O;
        printf("Player %d's turn.\n", player);
        while (1) {
            x = get_random_move();
            y = x % BOARD_SIZE;
            x = x / BOARD_SIZE;
            if (board[x][y] == EMPTY) {
                break;
            }
        }
        make_move(player, x, y);
        if (check_win() != EMPTY) {
            print_board();
            printf("Player %d wins!\n", player);
            return 0;
        }
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
    return 0;
}