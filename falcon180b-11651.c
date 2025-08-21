//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBoard(char board[][3], int player) {
    int i, j;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            if(board[i][j] == 1)
                printf("X ");
            else if(board[i][j] == 2)
                printf("O ");
            else
                printf("%d ", player);
        }
        printf("\n");
    }
}

int checkWin(char board[][3], int player) {
    int i, j;
    for(i=0; i<3; i++) {
        if(board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if(board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if(board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if(board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;
    return 0;
}

int checkTie(char board[][3]) {
    int i, j;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            if(board[i][j] == 1)
                return 0;
        }
    }
    return 1;
}

int main() {
    char board[3][3];
    int player = 1;
    int choice;
    int flag = 0;
    srand(time(NULL));
    int comp = rand() % 2 + 1;
    int turn = 0;
    int win = 0;
    int tie = 0;
    int playAgain = 1;

    while(playAgain) {
        system("clear");
        printf("Player 1: X, Player 2: O\n");
        printBoard(board, player);
        printf("\n");
        if(turn == 0) {
            printf("Player %d's turn\n", player);
            choice = rand() % 9;
            while(board[choice/3][choice%3]!= 0) {
                choice = rand() % 9;
            }
            board[choice/3][choice%3] = player;
            turn++;
        }
        else {
            printf("Player %d's turn\n", comp);
            choice = rand() % 9;
            while(board[choice/3][choice%3]!= 0) {
                choice = rand() % 9;
            }
            board[choice/3][choice%3] = comp;
            turn = 0;
        }
        win = checkWin(board, player);
        tie = checkTie(board);
        if(win) {
            printf("Player %d wins!\n", player);
            break;
        }
        else if(tie) {
            printf("It's a tie!\n");
            break;
        }
        else if(turn == 8) {
            printf("It's a tie!\n");
            break;
        }
    }

    if(playAgain) {
        printf("Do you want to play again? (y/n) ");
        scanf("%c", &choice);
        if(choice == 'y' || choice == 'Y') {
            main();
        }
        else {
            printf("Exiting...\n");
        }
    }

    return 0;
}