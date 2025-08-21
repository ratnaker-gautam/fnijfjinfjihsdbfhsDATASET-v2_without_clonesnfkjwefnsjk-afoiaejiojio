//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void print_board(int board[][3], int num_moves) {
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("   |   |   \n");
    printf("-----+-----+----- \n");
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("   |   |   \n");
    printf("-----+-----+----- \n");
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[2][0], board[2][1], board[2][2]);
    printf("   |   |   \n");
}

int is_board_full(int board[][3], int num_moves) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int is_winner(int board[][3], int num_moves) {
    if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][2]!= 0) {
        return 1;
    }
    if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][2]!= 0) {
        return 1;
    }
    if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][2]!= 0) {
        return 1;
    }
    if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[2][0]!= 0) {
        return 1;
    }
    if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[2][1]!= 0) {
        return 1;
    }
    if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[2][2]!= 0) {
        return 1;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2]!= 0) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[2][0]!= 0) {
        return 1;
    }
    return 0;
}

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int num_moves = 0;
    int player_x = 1, player_o = -1;

    while (is_board_full(board, num_moves) == 0 && num_moves < 9) {
        printf("Player %d, it is your turn.\n", player_x);
        print_board(board, num_moves);
        int move_x, move_o;
        scanf("%d %d", &move_x, &move_o);

        if (move_x == 1 && move_o == -1) {
            if (is_winner(board, num_moves) == 0) {
                board[move_x - 1][move_o - 1] = player_x;
                num_moves++;
                player_x = -player_x;
            } else {
                printf("Invalid move.\n");
            }
        } else if (move_x == -1 && move_o == 1) {
            if (is_winner(board, num_moves) == 0) {
                board[move_x - 1][move_o - 1] = player_o;
                num_moves++;
                player_o = -player_o;
            } else {
                printf("Invalid move.\n");
            }
        } else {
            printf("Invalid move.\n");
        }
    }

    if (is_winner(board, num_moves) == 0) {
        printf("It's a draw.\n");
    } else {
        if (player_x == 1) {
            printf("Player %d wins!\n", player_x);
        } else {
            printf("Player %d wins!\n", player_o);
        }
    }
    return 0;
}