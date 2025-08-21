//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 3
#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2
#define TIE 3

int board[SIZE][SIZE];
int turn = PLAYER1;
int winner = EMPTY;

void print_board();
int check_win();
void make_move(int player);
void ai_move();

int main() {
    // Initialize the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Game loop
    while (winner == EMPTY) {
        // Print the board
        print_board();

        // Get the player's move
        if (turn == PLAYER1) {
            make_move(PLAYER1);
        } else {
            ai_move();
        }

        // Check for a winner
        winner = check_win();
    }

    // Print the game result
    if (winner == PLAYER1) {
        printf("Player 1 wins!\n");
    } else if (winner == PLAYER2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                printf(" ");
            } else if (board[i][j] == PLAYER1) {
                printf("X");
            } else {
                printf("O");
            }
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
}

int check_win() {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] != EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return EMPTY;
}

void make_move(int player) {
    int row, col;

    do {
        printf("Player %d, enter row and column (1-3): ", player);
        scanf("%d %d", &row, &col);
        row--;
        col--;
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY);

    board[row][col] = player;
    turn = player == PLAYER1 ? PLAYER2 : PLAYER1;
}

void ai_move() {
    int best_score = -1000;
    int best_row = -1;
    int best_col = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER2;
                int score = minimax(PLAYER1, 0);
                board[i][j] = EMPTY;

                if (score > best_score) {
                    best_score = score;
                    best_row = i;
                    best_col = j;
                }
            }
        }
    }

    board[best_row][best_col] = PLAYER2;
    turn = PLAYER1;
}

int minimax(int player, int depth) {
    int winner = check_win();

    if (winner != EMPTY) {
        if (winner == PLAYER2) {
            return 10 - depth;
        } else if (winner == PLAYER1) {
            return -10 + depth;
        } else {
            return 0;
        }
    }

    int best_score;
    if (player == PLAYER2) {
        best_score = -1000;
    } else {
        best_score = 1000;
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player;
                int score = minimax(player == PLAYER2 ? PLAYER1 : PLAYER2, depth + 1);
                board[i][j] = EMPTY;

                if (player == PLAYER2) {
                    best_score = fmax(best_score, score);
                } else {
                    best_score = fmin(best_score, score);
                }
            }
        }
    }

    return best_score;
}