//Falcon-180B DATASET v1.0 Category: Table Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

void drawBoard(char board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 'X') {
                printf("X ");
            } else if(board[i][j] == 'O') {
                printf("O ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int checkWin(char board[SIZE][SIZE]) {
    int i;

    // Check horizontal lines
    for(i = 0; i < SIZE; i++) {
        if((board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
           (board[i][1] == board[i][0] && board[i][0] == board[i][2]) ||
           (board[i][2] == board[i][1] && board[i][1] == board[i][0])) {
            return 1;
        }
    }

    // Check vertical lines
    for(i = 0; i < SIZE; i++) {
        if((board[0][i] == board[1][i] && board[1][i] == board[2][i]) ||
           (board[1][i] == board[0][i] && board[0][i] == board[2][i]) ||
           (board[2][i] == board[1][i] && board[1][i] == board[0][i])) {
            return 1;
        }
    }

    // Check diagonal lines
    if((board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
       (board[0][2] == board[1][1] && board[1][1] == board[2][0])) {
        return 1;
    }

    return 0;
}

int main() {
    int i, j;
    char board[SIZE][SIZE];

    // Initialize board with empty spaces
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }

    int player = 1;
    int choice;
    do {
        system("clear");
        drawBoard(board);
        printf("\nPlayer %d's turn.\n", player);
        printf("Enter your choice (1-%d): ", SIZE*SIZE);
        scanf("%d", &choice);
        choice--;

        if(board[choice/SIZE][choice%SIZE] == '-') {
            if(player == 1) {
                board[choice/SIZE][choice%SIZE] = 'X';
                player = 2;
            } else {
                board[choice/SIZE][choice%SIZE] = 'O';
                player = 1;
            }
        } else {
            printf("Invalid move!\n");
        }

        if(checkWin(board) == 1) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

    } while(1);

    return 0;
}