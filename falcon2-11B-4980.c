//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_board(int board[3][3]);
void display_move(int board[3][3], int x, int y);
int check_win(int board[3][3]);
int choose_move(int board[3][3]);

int main() {
    int board[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    int move;

    srand(time(NULL));

    while (1) {
        print_board(board);

        move = choose_move(board);
        display_move(board, move / 3, move % 3);

        if (check_win(board)!= 0) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}

void print_board(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void display_move(int board[3][3], int x, int y) {
    board[x][y] = 2;
}

int check_win(int board[3][3]) {
    if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][0]!= 0) {
        return board[0][0];
    }
    if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][0]!= 0) {
        return board[1][0];
    }
    if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][0]!= 0) {
        return board[2][0];
    }
    if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[0][0]!= 0) {
        return board[0][0];
    }
    if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[0][1]!= 0) {
        return board[0][1];
    }
    if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[0][2]!= 0) {
        return board[0][2];
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0]!= 0) {
        return board[0][0];
    }
    if (board[2][0] == board[1][1] && board[1][1] == board[0][2] && board[2][0]!= 0) {
        return board[2][0];
    }
    return 0;
}

int choose_move(int board[3][3]) {
    int moves[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                moves[board[i][j]] = 1;
            }
        }
    }

    int best_move = -1;
    for (int i = 0; i < 9; i++) {
        if (moves[i] > 0) {
            best_move = i;
            break;
        }
    }

    return best_move;
}