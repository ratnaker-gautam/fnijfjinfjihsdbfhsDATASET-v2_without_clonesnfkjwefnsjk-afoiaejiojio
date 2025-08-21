//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef struct {
    int x;
    int y;
} Point;

void print_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;
    return 0;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
    int player = 1;
    while (1) {
        system("clear");
        print_board(board);
        Point p;
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[y][x]!= '-');
        board[y][x] = (player == 1)? 'X' : 'O';
        player = (player == 1)? 2 : 1;
        if (check_win(board, player)) {
            printf("%s wins!\n", (player == 1)? "Player 1" : "Player 2");
            break;
        }
    }
    return 0;
}