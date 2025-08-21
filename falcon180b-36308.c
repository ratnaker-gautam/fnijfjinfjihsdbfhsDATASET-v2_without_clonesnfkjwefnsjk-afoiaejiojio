//Falcon-180B DATASET v1.0 Category: Table Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void print_board(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    int player = 1;
    int choice;
    int x, y;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2 + '0';
        }
    }

    while (1) {
        system("clear");
        print_board(board);
        printf("\nPlayer %d's turn.\n", player);
        printf("Enter your move (row col): ");
        scanf("%d %d", &x, &y);
        if (board[x - 1][y - 1]!= '0' && board[x - 1][y - 1]!= 'X' && board[x - 1][y - 1]!= 'O') {
            board[x - 1][y - 1] = (player == 1)? 'X' : 'O';
            player = (player == 1)? 2 : 1;
        } else {
            printf("Invalid move.\n");
        }
        if (check_win(board)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }
    }

    return 0;
}

int check_win(char board[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return 1;
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}