//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[SIZE][SIZE];

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
}

int check_winner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return (board[i][0] == PLAYER) ? 10 : -10;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return (board[0][i] == PLAYER) ? 10 : -10;
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return (board[0][0] == PLAYER) ? 10 : -10;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return (board[0][2] == PLAYER) ? 10 : -10;

    return 0;  // No winner
}

int is_board_full() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;  // Board is not full
    return 1;  // Board is full
}

int minimax(int depth, int is_maximizing) {
    int score = check_winner();
    if (score == 10)
        return score - depth;
    if (score == -10)
        return score + depth;
    if (is_board_full())
        return 0;

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best_score = best_score > minimax(depth + 1, 0) ? best_score : minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best_score = best_score < minimax(depth + 1, 1) ? best_score : minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best_score;
    }
}

void ai_move() {
    int best_move_row = -1, best_move_col = -1;
    int best_value = -1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int move_value = minimax(0, 0);
                board[i][j] = EMPTY;

                if (move_value > best_value) {
                    best_move_row = i;
                    best_move_col = j;
                    best_value = move_value;
                }
            }
        }
    }

    board[best_move_row][best_move_col] = AI;
}

void player_move() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int main() {
    initialize_board();
    print_board();

    while (1) {
        player_move();
        print_board();
        int winner = check_winner();
        if (winner != 0) {
            printf("Player wins!\n");
            break;
        }
        if (is_board_full()) {
            printf("It's a tie!\n");
            break;
        }

        ai_move();
        print_board();
        winner = check_winner();
        if (winner != 0) {
            printf("AI wins!\n");
            break;
        }
        if (is_board_full()) {
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}