//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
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

int check_draw(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int get_empty_cell(int board[SIZE][SIZE]) {
    int row, col;
    srand(time(NULL));
    row = rand() % SIZE;
    col = rand() % SIZE;

    while (board[row][col]!= 0) {
        row = rand() % SIZE;
        col = rand() % SIZE;
    }

    return row * SIZE + col;
}

int main() {
    int board[SIZE][SIZE] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player = 1;
    int choice;
    int winner = 0;

    while (winner == 0) {
        system("clear");
        print_board(board);
        printf("\nPlayer %d's turn\n", player);

        choice = get_empty_cell(board);
        board[choice / SIZE][choice % SIZE] = player;

        winner = check_winner(board);
        if (winner == 0) {
            winner = check_draw(board);
        }

        if (winner == 1) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

        player = 3 - player;
    }

    return 0;
}