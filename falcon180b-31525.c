//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

int main() {
    srand(time(NULL));
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };
    int player = 1;
    int choice;
    int flag = 0;

    while (flag == 0) {
        system("clear");
        printf("Player 1: X and Player 2: O\n\n");
        printBoard(board);
        printf("\nPlayer %d's Turn", player);
        if (player % 2 == 0)
            printf(" (AI's Turn)");
        printf("\n");

        choice = rand() % 9;
        if (board[choice / 3][choice % 3]!= 'X' && board[choice / 3][choice % 3]!= 'O') {
            board[choice / 3][choice % 3] = (player % 2) + '0';
            flag = checkWin(board);
            player++;
        } else {
            printf("Invalid Move! Try Again.\n");
        }
    }

    if (player % 2 == 0)
        printf("AI Wins!");
    else
        printf("Player %d Wins!", (player - 1) / 2 + 1);

    return 0;
}