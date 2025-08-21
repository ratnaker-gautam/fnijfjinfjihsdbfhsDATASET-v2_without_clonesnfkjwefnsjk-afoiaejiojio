//Falcon-180B DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 10;
        }
    }
}

int check_win(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int player = 0;
    int moves = 0;
    int win = 0;
    int choice;
    int x, y;

    srand(time(NULL));
    generate_board(board);

    while (!win) {
        print_board(board);
        printf("Player %d's turn.\n", player + 1);
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (board[x][y]!= 0) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        board[x][y] = player + 1;
        moves++;
        if (moves == 9) {
            win = 1;
            printf("Tie game.\n");
        } else if (check_win(board)) {
            win = 1;
            printf("Player %d wins!\n", player + 1);
        } else {
            player =!player;
        }
    }

    return 0;
}