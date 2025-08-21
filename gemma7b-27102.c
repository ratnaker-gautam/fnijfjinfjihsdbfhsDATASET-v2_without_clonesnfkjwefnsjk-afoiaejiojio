//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

#define MOVE_INVALID -1
#define MOVE_FULL 0

int board[BOARD_SIZE][BOARD_SIZE] = {
    { MOVE_INVALID, MOVE_INVALID, MOVE_INVALID },
    { MOVE_INVALID, MOVE_INVALID, MOVE_INVALID },
    { MOVE_INVALID, MOVE_INVALID, MOVE_INVALID }
};

int get_available_move(int x, int y) {
    if (board[x][y] != MOVE_INVALID) {
        return MOVE_INVALID;
    }
    return 0;
}

int make_move(int x, int y, int player) {
    if (get_available_move(x, y) == MOVE_INVALID) {
        return MOVE_INVALID;
    }
    board[x][y] = player;
    return 0;
}

int check_win(int player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    return 0;
}

int main() {
    int move_count = 0;
    int player = PLAYER_X;
    int game_status = MOVE_FULL;

    while (game_status != MOVE_FULL && game_status != 1) {
        int x, y;
        printf("Enter move (x, y): ");
        scanf("%d %d", &x, &y);

        if (make_move(x, y, player) == MOVE_INVALID) {
            printf("Invalid move.\n");
            continue;
        }

        move_count++;
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        game_status = check_win(player);
    }

    if (game_status == 1) {
        printf("Congratulations, %c won!\n", player);
    } else {
        printf("It's a draw.\n");
    }

    return 0;
}