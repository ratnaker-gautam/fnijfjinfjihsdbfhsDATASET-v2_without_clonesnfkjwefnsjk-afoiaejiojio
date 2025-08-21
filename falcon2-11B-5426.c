//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    int moves[8][8];

    int player1_turn = 1;

    srand(time(0));

    printf("Welcome to Chess AI!\n");

    while (1) {
        printf("\n%c's turn:\n", (player1_turn == 1)? 'P' : 'C');

        printf("Select a move:\n");

        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j]!= 0) {
                    moves[i][j] = board[i][j];
                    printf("%d", board[i][j]);
                }
            }
            printf("\n");
        }

        printf("\n");

        int move_row, move_col;

        printf("Enter the row and column of the move: ");

        scanf("%d %d", &move_row, &move_col);

        if (move_row >= 0 && move_row < 8 && move_col >= 0 && move_col < 8) {
            if (board[move_row][move_col]!= 0) {
                printf("Move already taken. Try again.\n");
                continue;
            }

            if (board[move_row][move_col] == 0) {
                board[move_row][move_col] = player1_turn;

                if (player1_turn == 1) {
                    player1_turn = 2;
                } else {
                    player1_turn = 1;
                }
            } else {
                printf("Invalid move. Try again.\n");
                continue;
            }

            printf("Move (%d, %d) taken.\n", move_row, move_col);
            printf("\n");

            if (check_win(board, player1_turn)) {
                printf("Player 1 wins!\n");
                break;
            }

            if (check_draw(board)) {
                printf("Game drawn.\n");
                break;
            }
        }

        printf("Enter 'q' to quit or any other key to continue: ");

        char input;

        scanf("%c", &input);

        if (input == 'q') {
            break;
        }

        if (player1_turn == 2) {
            player1_turn = 1;
        } else {
            player1_turn = 2;
        }
    }

    return 0;
}

int check_win(int board[8][8], int player) {
    int winning_moves[8][8] = {
        {0, 1, 2, 3, 4, 5, 6, 7},
        {1, 0, 7, 6, 5, 4, 3, 2},
        {2, 7, 0, 1, 8, 9, 10, 11},
        {3, 6, 1, 0, 2, 3, 4, 5},
        {4, 5, 8, 2, 0, 1, 6, 7},
        {5, 4, 9, 3, 1, 0, 7, 6},
        {6, 3, 10, 4, 5, 8, 0, 1},
        {7, 2, 11, 5, 4, 9, 6, 0},
        {8, 11, 10, 3, 2, 7, 6, 5},
        {9, 10, 11, 4, 3, 8, 7, 6},
        {10, 11, 8, 5, 4, 9, 2, 3},
        {11, 7, 6, 5, 10, 11, 3, 4},
    };

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (winning_moves[i][j] == (player * -1 + 8) % 8) {
                return 1;
            }
        }
    }

    return 0;
}

int check_draw(int board[8][8]) {
    int draw_conditions[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (draw_conditions[0][0] == 1 || draw_conditions[0][1] == 1 || draw_conditions[0][2] == 1 ||
        draw_conditions[0][3] == 1 || draw_conditions[0][4] == 1 || draw_conditions[0][5] == 1 ||
        draw_conditions[0][6] == 1 || draw_conditions[0][7] == 1 ||
        draw_conditions[1][0] == 1 || draw_conditions[1][1] == 1 || draw_conditions[1][2] == 1 ||
        draw_conditions[1][3] == 1 || draw_conditions[1][4] == 1 || draw_conditions[1][5] == 1 ||
        draw_conditions[1][6] == 1 || draw_conditions[1][7] == 1 ||
        draw_conditions[2][0] == 1 || draw_conditions[2][1] == 1 || draw_conditions[2][2] == 1 ||
        draw_conditions[2][3] == 1 || draw_conditions[2][4] == 1 || draw_conditions[2][5] == 1 ||
        draw_conditions[2][6] == 1 || draw_conditions[2][7] == 1 ||
        draw_conditions[3][0] == 1 || draw_conditions[3][1] == 1 || draw_conditions[3][2] == 1 ||
        draw_conditions[3][3] == 1 || draw_conditions[3][4] == 1 || draw_conditions[3][5] == 1 ||
        draw_conditions[3][6] == 1 || draw_conditions[3][7] == 1 ||
        draw_conditions[4][0] == 1 || draw_conditions[4][1] == 1 || draw_conditions[4][2] == 1 ||
        draw_conditions[4][3] == 1 || draw_conditions[4][4] == 1 || draw_conditions[4][5] == 1 ||
        draw_conditions[4][6] == 1 || draw_conditions[4][7] == 1 ||
        draw_conditions[5][0] == 1 || draw_conditions[5][1] == 1 || draw_conditions[5][2] == 1 ||
        draw_conditions[5][3] == 1 || draw_conditions[5][4] == 1 || draw_conditions[5][5] == 1 ||
        draw_conditions[5][6] == 1 || draw_conditions[5][7] == 1 ||
        draw_conditions[6][0] == 1 || draw_conditions[6][1] == 1 || draw_conditions[6][2] == 1 ||
        draw_conditions[6][3] == 1 || draw_conditions[6][4] == 1 || draw_conditions[6][5] == 1 ||
        draw_conditions[6][6] == 1 || draw_conditions[6][7] == 1 ||
        draw_conditions[7][0] == 1 || draw_conditions[7][1] == 1 || draw_conditions[7][2] == 1 ||
        draw_conditions[7][3] == 1 || draw_conditions[7][4] == 1 || draw_conditions[7][5] == 1 ||
        draw_conditions[7][6] == 1 || draw_conditions[7][7] == 1) {
            return 1;
        }

    return 0;
}