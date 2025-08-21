//Falcon-180B DATASET v1.0 Category: Table Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 9
#define PLAYERS 2

char board[BOARD_SIZE][BOARD_SIZE];
int player = 1;
int choice;
int flag = 0;

void drawBoard() {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] == 'X')
                printf("X ");
            else if(board[i][j] == 'O')
                printf("O ");
            else
                printf("%d ", ++choice);
        }
        printf("\n");
    }
}

int checkWin() {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return 1;
    }
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    if(board[0][0] == board[1][0] && board[1][0] == board[2][0])
        return 1;
    if(board[0][1] == board[1][1] && board[1][1] == board[2][1])
        return 1;
    if(board[0][2] == board[1][2] && board[1][2] == board[2][2])
        return 1;

    return 0;
}

int main() {
    srand(time(0));
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = (rand() % 2)? 'X' : 'O';
        }
    }
    system("clear");
    drawBoard();
    while(1) {
        printf("\nPlayer %d's turn: ", player);
        scanf("%d", &choice);
        if(choice < 1 || choice > BOARD_SIZE * BOARD_SIZE) {
            printf("Invalid move, try again.\n");
            continue;
        }
        if(board[choice / BOARD_SIZE][choice % BOARD_SIZE]!= 'X' &&
           board[choice / BOARD_SIZE][choice % BOARD_SIZE]!= 'O') {
            board[choice / BOARD_SIZE][choice % BOARD_SIZE] = (player == 1)? 'X' : 'O';
            player = (player == 1)? 2 : 1;
            flag = 0;
        } else {
            printf("Invalid move, try again.\n");
        }
        if(flag)
            break;
        system("clear");
        drawBoard();
        if(checkWin()) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }
    }
    return 0;
}