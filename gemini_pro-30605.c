//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O -1
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];
int player = PLAYER_X;

bool game_over = false;
int winner = EMPTY;

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_X) {
                printf("X ");
            } else if (board[i][j] == PLAYER_O) {
                printf("O ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

bool check_winner() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            winner = board[i][0];
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            winner = board[0][j];
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        winner = board[0][0];
        return true;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        winner = board[0][2];
        return true;
    }

    return false;
}

bool check_tie() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

int minimax(int depth, bool maximizing_player) {
    if (check_winner()) {
        return winner * depth;
    } else if (check_tie()) {
        return 0;
    }

    int best_score = maximizing_player ? INT_MIN : INT_MAX;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = maximizing_player ? PLAYER_X : PLAYER_O;
                int score = minimax(depth + 1, !maximizing_player);
                board[i][j] = EMPTY;
                if (maximizing_player) {
                    best_score = fmax(best_score, score);
                } else {
                    best_score = fmin(best_score, score);
                }
            }
        }
    }
    return best_score;
}

void ai_move() {
    int best_score = INT_MIN;
    int best_i = -1;
    int best_j = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O;
                int score = minimax(0, false);
                board[i][j] = EMPTY;
                if (score > best_score) {
                    best_score = score;
                    best_i = i;
                    best_j = j;
                }
            }
        }
    }
    board[best_i][best_j] = PLAYER_O;
}

void human_move() {
    int i, j;
    printf("Enter row and column (0-2): ");
    scanf("%d %d", &i, &j);
    if (i < 0 || i > 2 || j < 0 || j > 2 || board[i][j] != EMPTY) {
        printf("Invalid move. Try again.\n");
        human_move();
    } else {
        board[i][j] = PLAYER_X;
    }
}

int main() {
    while (!game_over) {
        print_board();
        if (player == PLAYER_X) {
            human_move();
        } else {
            ai_move();
        }
        game_over = check_winner() || check_tie();
        player = -player;
    }

    if (winner == PLAYER_X) {
        printf("Player X wins!\n");
    } else if (winner == PLAYER_O) {
        printf("Player O wins!\n");
    } else {
        printf("Tie game!\n");
    }

    return 0;
}