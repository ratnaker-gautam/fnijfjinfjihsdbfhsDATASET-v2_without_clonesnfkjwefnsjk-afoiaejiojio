//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10
#define MOVE_UP 0
#define MOVE_DOWN 1
#define MOVE_LEFT 2
#define MOVE_RIGHT 3

struct Checker {
    char color;
    int row;
    int col;
};

struct Board {
    struct Checker checkers[SIZE][SIZE];
    int turn;
};

void init_board(struct Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->checkers[i][j].color = (i % 2) ? 'X' : 'O';
            board->checkers[i][j].row = i;
            board->checkers[i][j].col = j;
        }
    }
    board->turn = 1;
}

void print_board(struct Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board->checkers[i][j].color);
        }
        printf("\n");
    }
}

void move_checker(struct Board *board, int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        printf("Invalid move\n");
        return;
    }
    if (board->checkers[row][col].color == 'X') {
        board->checkers[row][col].color = 'O';
    } else if (board->checkers[row][col].color == 'O') {
        board->checkers[row][col].color = 'X';
    }
    board->turn = (board->turn == 1) ? 2 : 1;
}

int is_game_over(struct Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board->checkers[i][j].color == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    struct Board board;
    init_board(&board);

    char move;
    do {
        print_board(&board);
        printf("Enter move (row, col): ");
        scanf("%d%d", &move, &move);
        move_checker(&board, move / 10, move % 10);
    } while (!is_game_over(&board));

    if (is_game_over(&board)) {
        printf("Game over. %c wins\n", board.turn == 1 ? 'X' : 'O');
    }

    return 0;
}