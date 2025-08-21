//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 3

char board[N][N];
char player = 'X', ai = 'O';

void init_board() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = ' ';
}

void print_board() {
    printf("Current board:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c", board[i][j]);
            if (j < N - 1) printf("|");
        }
        printf("\n");
        if (i < N - 1) printf("-----\n");
    }
}

bool check_win(char mark) {
    for (int i = 0; i < N; i++)
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark))
            return true;
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) return true;
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) return true;
    return false;
}

bool is_full() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] == ' ') return false;
    return true;
}

int minimax(int depth, bool isMaximizing) {
    if (check_win(ai)) return 10 - depth;
    if (check_win(player)) return depth - 10;
    if (is_full()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, false);
                    board[i][j] = ' ';
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, true);
                    board[i][j] = ' ';
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        return bestScore;
    }
}

void best_move() {
    int move_row = -1, move_col = -1;
    int bestScore = -1000;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int score = minimax(0, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    board[move_row][move_col] = ai;
}

void player_move() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < N && col >= 0 && col < N && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    init_board();
    while (true) {
        print_board();
        if (check_win(player)) {
            printf("You win!\n");
            break;
        }
        if (is_full()) {
            printf("It's a draw!\n");
            break;
        }
        player_move();
        if (check_win(player)) {
            print_board();
            printf("You win!\n");
            break;
        }
        if (is_full()) {
            print_board();
            printf("It's a draw!\n");
            break;
        }
        best_move();
        if (check_win(ai)) {
            print_board();
            printf("AI wins!\n");
            break;
        }
    }
    return 0;
}