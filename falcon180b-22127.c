//Falcon-180B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_PLAYERS 2
#define NUM_ROUNDS 10

enum player_t {
    PLAYER1,
    PLAYER2
};

enum cell_t {
    EMPTY = 0,
    PLAYER1_CELL,
    PLAYER2_CELL
};

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf("-");
                    break;
                case PLAYER1_CELL:
                    printf("X");
                    break;
                case PLAYER2_CELL:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[BOARD_SIZE][BOARD_SIZE] = { {EMPTY} };
    int player_turn = PLAYER1;
    int num_rounds_left = NUM_ROUNDS;

    while (num_rounds_left > 0) {
        printf("\nRound %d\n", NUM_ROUNDS - num_rounds_left + 1);
        print_board(board);
        if (player_turn == PLAYER1) {
            printf("Player 1's turn\n");
        } else {
            printf("Player 2's turn\n");
        }
        int x, y;
        scanf("%d %d", &x, &y);
        if (board[x][y] == EMPTY) {
            board[x][y] = player_turn == PLAYER1? PLAYER1_CELL : PLAYER2_CELL;
            num_rounds_left--;
        } else {
            printf("Cell already occupied\n");
        }
        player_turn = player_turn == PLAYER1? PLAYER2 : PLAYER1;
    }

    printf("\nGame over\n");
    return 0;
}