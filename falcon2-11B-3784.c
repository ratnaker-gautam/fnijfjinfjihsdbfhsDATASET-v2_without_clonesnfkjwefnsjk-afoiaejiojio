//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// define constants
#define WHITE 1
#define BLACK 2
#define EMPTY 0
#define MAX_BOARD_SIZE 8
#define MAX_MOVES 50

int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE] = { { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
                                   { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY } };

int evaluate_board(int board[][MAX_BOARD_SIZE], int player) {
    // evaluate the current board position
    int score = 0;
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (board[i][j] == WHITE) {
                score += 100;
            } else if (board[i][j] == BLACK) {
                score -= 100;
            }
        }
    }

    // check for checkmate
    int white_king_row = board[5][3];
    int black_king_row = board[6][3];
    if (white_king_row == 6 && black_king_row == 1) {
        return -1000;
    } else if (white_king_row == 1 && black_king_row == 6) {
        return 1000;
    }

    return score;
}

void generate_random_move(int board[][MAX_BOARD_SIZE], int *move) {
    // generate a random move on the board
    int move_count = 0;
    int random_move = 0;
    while (move_count < MAX_MOVES) {
        int x = rand() % MAX_BOARD_SIZE;
        int y = rand() % MAX_BOARD_SIZE;
        if (board[x][y] == EMPTY) {
            random_move = (x * MAX_BOARD_SIZE) + y;
            move[move_count] = random_move;
            move_count++;
            break;
        }
    }
}

void print_board(int board[][MAX_BOARD_SIZE]) {
    // print the current board position
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (board[i][j] == WHITE) {
                printf("W ");
            } else if (board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void play_game() {
    // play the game
    int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    int white_move[MAX_MOVES];
    int black_move[MAX_MOVES];

    int white_score = evaluate_board(board, WHITE);
    int black_score = evaluate_board(board, BLACK);

    int white_move_index = 0;
    int black_move_index = 0;

    while (white_score >= 0 && black_score >= 0) {
        if (white_score > black_score) {
            // white's turn
            generate_random_move(board, white_move);
            print_board(board);
            printf("White's move: %d\n", white_move[white_move_index]);
            white_score = evaluate_board(board, WHITE);
            white_move_index++;
        } else {
            // black's turn
            generate_random_move(board, black_move);
            print_board(board);
            printf("Black's move: %d\n", black_move[black_move_index]);
            black_score = evaluate_board(board, BLACK);
            black_move_index++;
        }
    }

    // check for a winner
    if (white_score == 1000) {
        printf("White wins!\n");
    } else if (black_score == 1000) {
        printf("Black wins!\n");
    } else {
        printf("It's a draw!\n");
    }
}

int main() {
    srand(time(NULL));
    play_game();
    return 0;
}