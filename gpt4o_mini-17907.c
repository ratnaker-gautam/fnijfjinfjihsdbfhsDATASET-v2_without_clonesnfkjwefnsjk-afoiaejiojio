//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[3][3] = {
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY}
};

void print_board() {
    printf("    0   1   2\n");
    for (int i = 0; i < 3; i++) {
        printf("%d", i);
        for (int j = 0; j < 3; j++) {
            printf("  %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("   ---|---|---\n");
    }
    printf("\n");
}

int check_winner() {
    for (int i = 0; i < 3; i++) {
        // Check rows
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return board[i][0];
        // Check columns
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return board[0][i];
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];
    return EMPTY;
}

int is_board_full() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

int minimax(int depth, int is_maximizing) {
    char winner = check_winner();
    if (winner == AI) return 10 - depth;
    if (winner == PLAYER) return depth - 10;
    if (is_board_full()) return 0;

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > best_score) best_score = score;
                }
            }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < best_score) best_score = score;
                }
            }
        return best_score;
    }
}

void ai_move() {
    int best_score = -1000;
    int move_row = -1, move_col = -1;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > best_score) {
                    best_score = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }

    board[move_row][move_col] = AI;
    printf("AI wishes to guide you with love at position (%d, %d)\n", move_row, move_col);
}

void player_move() {
    int row, col;
    printf("Dearest player, enter your move (row and column) as 'row col': ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != EMPTY) {
        printf("Oh my love, that position is taken or out of bounds. Try again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = PLAYER;
}

int main() {
    printf("Welcome to the Romantic Tic Tac Toe!\n");

    while (1) {
        print_board();
        player_move();
        if (check_winner() == PLAYER) {
            print_board();
            printf("Congratulations my love! You have conquered the game!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("Alas! It's a tie, my sweet. Let's play again!\n");
            break;
        }

        ai_move();
        if (check_winner() == AI) {
            print_board();
            printf("The AI has won, darling. It seems love has its own strategies!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("Alas! It's a tie, my sweet. Let’s play again!\n");
            break;
        }
    }

    return 0;
}