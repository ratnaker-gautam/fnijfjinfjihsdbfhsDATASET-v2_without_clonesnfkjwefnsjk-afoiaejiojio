//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player_symbol = 'X';
char ai_symbol = 'O';

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void print_board() {
    printf("Current board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

bool is_winner(char symbol) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }
    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool is_board_full() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

void player_move() {
    int row, col;
    printf("Enter your move (row and column): ");
    while (true) {
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player_symbol;
            break;
        } else {
            printf("Invalid move! Try again: ");
        }
    }
}

int evaluate_board() {
    if (is_winner(ai_symbol)) return +10;
    if (is_winner(player_symbol)) return -10;
    return 0;
}

int minimax(int depth, bool is_maximizing) {
    int score = evaluate_board();
    if (score == 10 || score == -10) {
        return score;
    }
    if (is_board_full()) {
        return 0;
    }

    if (is_maximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai_symbol;
                    best = (best > minimax(depth + 1, false)) ? best : minimax(depth + 1, false);
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player_symbol;
                    best = (best < minimax(depth + 1, true)) ? best : minimax(depth + 1, true);
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    }
}

void ai_move() {
    int best_value = -1000;
    int move_row = -1;
    int move_col = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai_symbol;
                int move_value = minimax(0, false);
                board[i][j] = ' ';
                if (move_value > best_value) {
                    best_value = move_value;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    }
    
    board[move_row][move_col] = ai_symbol;
    printf("AI chooses position (%d, %d)\n", move_row, move_col);
}

void play_game() {
    initialize_board();
    print_board();
    
    while (true) {
        player_move();
        print_board();
        
        if (is_winner(player_symbol)) {
            printf("You win!\n");
            break;
        }
        
        if (is_board_full()) {
            printf("It's a draw!\n");
            break;
        }
        
        ai_move();
        print_board();
        
        if (is_winner(ai_symbol)) {
            printf("AI wins!\n");
            break;
        }
        
        if (is_board_full()) {
            printf("It's a draw!\n");
            break;
        }
    }
}

int main() {
    printf("Welcome to Tic Tac Toe!\n");
    play_game();
    return 0;
}