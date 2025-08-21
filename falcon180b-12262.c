//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBoard(int board[3][3]) {
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int board[3][3]) {
    //Check rows
    for(int i=0; i<3; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    //Check columns
    for(int j=0; j<3; j++) {
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

    //Check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    int board[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int player = 1;
    int choice;

    srand(time(0));

    while(1) {
        system("clear");
        printBoard(board);
        printf("\nPlayer %d's turn.\n", player);

        choice = rand() % 9 + 1;
        if(choice == 1 && board[0][0]!= 1) {
            board[0][0] = player;
        }
        else if(choice == 2 && board[0][1]!= 2) {
            board[0][1] = player;
        }
        else if(choice == 3 && board[0][2]!= 3) {
            board[0][2] = player;
        }
        else if(choice == 4 && board[1][0]!= 4) {
            board[1][0] = player;
        }
        else if(choice == 5 && board[1][1]!= 5) {
            board[1][1] = player;
        }
        else if(choice == 6 && board[1][2]!= 6) {
            board[1][2] = player;
        }
        else if(choice == 7 && board[2][0]!= 7) {
            board[2][0] = player;
        }
        else if(choice == 8 && board[2][1]!= 8) {
            board[2][1] = player;
        }
        else if(choice == 9 && board[2][2]!= 9) {
            board[2][2] = player;
        }

        if(checkWin(board)) {
            printf("\n%d wins!\n", player);
            break;
        }

        player =!player;
    }

    return 0;
}