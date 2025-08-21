//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

void initialize_board() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void display_board() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

bool check_winner(char mark) {
    // check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    // check diagonals
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return true;
    }
    return false;
}

bool is_board_full() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

int minimax(int depth, bool is_maximizing) {
    if (check_winner(ai)) return 10 - depth;
    if (check_winner(player)) return depth - 10;
    if (is_board_full()) return 0;

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, false);
                    board[i][j] = ' ';
                    if (score > best_score) best_score = score;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, true);
                    board[i][j] = ' ';
                    if (score < best_score) best_score = score;
                }
            }
        }
        return best_score;
    }
}

void ai_move() {
    int best_score = -1000;
    int move_row = -1;
    int move_col = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int score = minimax(0, false);
                board[i][j] = ' ';
                if (score > best_score) {
                    best_score = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    }

    board[move_row][move_col] = ai;
    printf("AI has made its move: \n");
    display_board();
}

void player_move() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column: 0, 1, or 2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    printf("Player has made its move: \n");
    display_board();
}

int main() {
    initialize_board();
    display_board();

    while (true) {
        player_move();
        if (check_winner(player)) {
            printf("Congratulations! Player wins!\n");
            break;
        }
        if (is_board_full()) {
            printf("It's a draw!\n");
            break;
        }

        ai_move();
        if (check_winner(ai)) {
            printf("AI wins! Better luck next time!\n");
            break;
        }
        if (is_board_full()) {
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}