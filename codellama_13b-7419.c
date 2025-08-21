//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 3
#define COLS 3

void display_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int evaluate_board(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 'X') {
                return 10;
            } else if (board[i][j] == 'O') {
                return -10;
            }
        }
    }
    return 0;
}

int minimax(char board[ROWS][COLS], int depth, int is_max) {
    int score = evaluate_board(board);
    if (score == 10) {
        return score - depth;
    } else if (score == -10) {
        return score + depth;
    } else if (depth == 0) {
        return 0;
    }

    int best_move = 0;
    int best_score = is_max ? -1000 : 1000;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = is_max ? 'X' : 'O';
                int score = minimax(board, depth - 1, !is_max);
                board[i][j] = ' ';
                if (is_max) {
                    if (score > best_score) {
                        best_score = score;
                        best_move = i * COLS + j;
                    }
                } else {
                    if (score < best_score) {
                        best_score = score;
                        best_move = i * COLS + j;
                    }
                }
            }
        }
    }
    return best_score;
}

int main() {
    char board[ROWS][COLS] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    int move;

    srand(time(NULL));
    printf("Welcome to Tic Tac Toe!\n");

    while (1) {
        display_board(board);
        move = minimax(board, 9, 1);
        board[move / COLS][move % COLS] = 'X';
        if (evaluate_board(board) == 10) {
            display_board(board);
            printf("You lost!\n");
            break;
        }

        move = minimax(board, 9, 0);
        board[move / COLS][move % COLS] = 'O';
        if (evaluate_board(board) == -10) {
            display_board(board);
            printf("You won!\n");
            break;
        }
    }

    return 0;
}