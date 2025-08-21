//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player = 1;
    int choice;

    srand(time(NULL));

    while(1) {
        system("clear");
        printf("Player %d's turn\n", player);
        printf("Enter your move (1-9): ");
        scanf("%d", &choice);

        if(choice < 1 || choice > 9) {
            printf("Invalid move. Skipping turn.\n");
            continue;
        }

        int row = (choice-1)/3;
        int col = (choice-1)%3;

        if(board[row][col]!= 0) {
            printf("Invalid move. Skipping turn.\n");
            continue;
        }

        board[row][col] = player;

        if(check_win(board, player)) {
            printf("Player %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    return 0;
}

int check_win(int board[3][3], int player) {
    for(int i=0; i<3; i++) {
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