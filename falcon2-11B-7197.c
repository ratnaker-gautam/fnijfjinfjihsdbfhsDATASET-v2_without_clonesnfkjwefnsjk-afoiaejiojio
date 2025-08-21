//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int num, i, j;
    char board[9][9];
    int won = 0;

    printf("Welcome to Tic Tac Toe!\n");
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (j == 3 || j == 6)
                printf(" | ");
            else if (j == 4 || j == 5)
                printf("-+---+-\n");
            else
                printf("   | ");
        }
        printf(" \n");
    }
    printf("Player 1: X\nPlayer 2: O\n");

    for (i = 0; i < 9; i++) {
        if (i == 0 || i == 3 || i == 6)
            printf(" | ");
        else
            printf("   | ");
        for (j = 0; j < 9; j++) {
            if (j == 0 || j == 3 || j == 6)
                printf(" | ");
            else
                printf("   | ");
        }
        printf(" \n");
    }

    printf("Player 1: \nPlayer 2: \n");

    while (won == 0) {
        printf("Enter the row and column of your move: ");
        scanf("%d %d", &num, &num);
        if (board[num][num] == 'X' || board[num][num] == 'O')
            printf("Invalid move. Try again.\n");
        else {
            board[num][num] = 'X';
            if (num == 0 || num == 3 || num == 6)
                printf(" | ");
            else
                printf("   | ");
            for (j = 0; j < 9; j++) {
                if (j == 0 || j == 3 || j == 6)
                    printf(" | ");
                else
                    printf("   | ");
            }
            printf(" \n");
            if (num == 0 || num == 3 || num == 6)
                printf(" | ");
            else
                printf("   | ");
            for (j = 0; j < 9; j++) {
                if (j == 0 || j == 3 || j == 6)
                    printf(" | ");
                else
                    printf("   | ");
            }
            printf(" \n");
        }
        if (num == 0 || num == 3 || num == 6) {
            if (board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X')
                won = 1;
            else if (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X')
                won = 1;
            else if (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X')
                won = 1;
            else if (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X')
                won = 1;
        }
        else if (num == 1 || num == 4 || num == 7) {
            if (board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X')
                won = 1;
            else if (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X')
                won = 1;
            else if (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X')
                won = 1;
            else if (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X')
                won = 1;
        }
        else if (num == 2 || num == 5 || num == 8) {
            if (board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X')
                won = 1;
            else if (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X')
                won = 1;
            else if (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X')
                won = 1;
            else if (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X')
                won = 1;
            else if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X')
                won = 1;
        }
        if (won == 1) {
            printf("Player %d wins!\n", won);
            break;
        }
    }

    return 0;
}