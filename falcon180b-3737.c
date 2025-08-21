//Falcon-180B DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void drawBoard(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                printf("X");
            } else if(board[i][j] == -1) {
                printf("O");
            } else {
                printf("%d", board[i][j] + 1);
            }
        }
        printf("\n");
    }
}

int checkWin(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    return 0;
}

int main() {
    int board[SIZE][SIZE] = {0};
    srand(time(0));

    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2 * -1;
        }
    }

    printf("Welcome to Tic Tac Toe!\n");

    while(1) {
        int player = 1;
        int choice;
        system("clear");
        drawBoard(board);
        printf("Player %d's turn.\n", player);
        printf("Enter your choice (1-%d): ", SIZE * SIZE);
        scanf("%d", &choice);
        if(choice < 1 || choice > SIZE * SIZE) {
            printf("Invalid choice.\n");
            continue;
        }
        int row = choice / SIZE;
        int col = choice % SIZE;

        if(board[row][col]!= 0) {
            printf("Spot already taken.\n");
            continue;
        }

        board[row][col] = player;

        if(checkWin(board)!= 0) {
            drawBoard(board);
            printf("Player %d wins!\n", player);
            break;
        } else if(checkWin(board) == 0) {
            drawBoard(board);
            printf("It's a tie!\n");
            break;
        }

        player = -player;
    }

    return 0;
}