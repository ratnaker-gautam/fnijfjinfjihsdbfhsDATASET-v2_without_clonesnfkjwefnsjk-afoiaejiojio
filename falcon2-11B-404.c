//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{
    int board[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    int player, turn = 1;
    int win = 0;

    while (win == 0) {
        printf("Player %d's turn\n", turn);
        printf("Enter your move (1-9): ");
        scanf("%d", &player);

        if (player > 9 || player < 1) {
            printf("Invalid move. Try again.\n");
        } else {
            board[player - 1][turn - 1] = turn;

            if (turn % 2 == 1) {
                turn++;
            } else {
                turn--;
            }

            if (turn == 10) {
                printf("Tie game\n");
                win = 1;
            } else if (checkWin(board)) {
                printf("Player %d wins!\n", turn);
                win = turn;
            }
        }
    }

    printf("Game Over\n");
    return 0;
}

int checkWin(int board[3][3])
{
    int i, j;
    int win = 0;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0]!= 0) {
            win = board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i]!= 0) {
            win = board[0][i];
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0]!= 0) {
        win = board[0][0];
    }

    if (board[2][0] == board[1][1] && board[1][1] == board[0][2] && board[2][0]!= 0) {
        win = board[2][0];
    }

    return win;
}