//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define MAX_DEPTH 3

char board[SIZE][SIZE];

void initialize_board() {
    memset(board, ' ', sizeof(board));
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = 'P'; // White Pawns
        board[6][i] = 'p'; // Black Pawns
    }
    board[0][0] = board[0][7] = 'R'; // White Rooks
    board[7][0] = board[7][7] = 'r'; // Black Rooks
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------\n");
    }
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col) {
    char piece = board[start_row][start_col];
    if (piece == 'P') { // White Pawn
        return (end_row == start_row + 1 && end_col == start_col && board[end_row][end_col] == ' ') ||
               (end_row == start_row + 1 && abs(end_col - start_col) == 1 && board[end_row][end_col] == 'p');
    }
    if (piece == 'p') { // Black Pawn
        return (end_row == start_row - 1 && end_col == start_col && board[end_row][end_col] == ' ') ||
               (end_row == start_row - 1 && abs(end_col - start_col) == 1 && board[end_row][end_col] == 'P');
    }
    if (piece == 'R' || piece == 'r') { // Rook
        if (start_row == end_row) { // Horizontal move
            for (int j = start_col + 1; j < end_col; j++) {
                if (board[start_row][j] != ' ') return 0;
            }
            return 1;
        }
        if (start_col == end_col) { // Vertical move
            for (int i = start_row + 1; i < end_row; i++) {
                if (board[i][start_col] != ' ') return 0;
            }
            return 1;
        }
    }
    return 0;
}

void make_move(int start_row, int start_col, int end_row, int end_col) {
    board[end_row][end_col] = board[start_row][start_col];
    board[start_row][start_col] = ' ';
}

int evaluate_board() {
    int value = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'P') value += 1;
            if (board[i][j] == 'p') value -= 1;
            if (board[i][j] == 'R') value += 5;
            if (board[i][j] == 'r') value -= 5;
        }
    }
    return value;
}

int minimax(int depth, int is_maximizing_player) {
    if (depth == 0) return evaluate_board();

    if (is_maximizing_player) {
        int best_value = -1000; // Smallest possible value
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == 'P') {
                    for (int k = 0; k < SIZE; k++) {
                        if (is_valid_move(i, j, i + 1, k)) {
                            make_move(i, j, i + 1, k);
                            best_value = best_value > minimax(depth - 1, 0) ? best_value : minimax(depth - 1, 0);
                            // Undo move
                            make_move(i + 1, k, i, j);
                        }
                    }
                }
            }
        }
        return best_value;
    } else {
        int best_value = 1000; // Largest possible value
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == 'p') {
                    for (int k = 0; k < SIZE; k++) {
                        if (is_valid_move(i, j, i - 1, k)) {
                            make_move(i, j, i - 1, k);
                            best_value = best_value < minimax(depth - 1, 1) ? best_value : minimax(depth - 1, 1);
                            // Undo move
                            make_move(i - 1, k, i, j);
                        }
                    }
                }
            }
        }
        return best_value;
    }
}

int main() {
    initialize_board();
    print_board();

    while (1) {
        char user_input[6];
        printf("Your move (e.g. e2 e4): ");
        fgets(user_input, sizeof(user_input), stdin);
        int start_row = SIZE - (user_input[1] - '0');
        int start_col = user_input[0] - 'a';
        int end_row = SIZE - (user_input[4] - '0');
        int end_col = user_input[3] - 'a';

        if (is_valid_move(start_row, start_col, end_row, end_col)) {
            make_move(start_row, start_col, end_row, end_col);
            print_board();
        } else {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // AI's turn
        printf("AI is thinking...\n");
        int best_value = -1000;
        int best_move_start_row = -1, best_move_start_col = -1, best_move_end_row = -1, best_move_end_col = -1;

        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == 'P') {
                    for (int k = 0; k < SIZE; k++) {
                        if (is_valid_move(i, j, i + 1, k)) {
                            make_move(i, j, i + 1, k);
                            int move_value = minimax(MAX_DEPTH, 0);
                            if (move_value > best_value) {
                                best_value = move_value;
                                best_move_start_row = i;
                                best_move_start_col = j;
                                best_move_end_row = i + 1;
                                best_move_end_col = k;
                            }
                            make_move(i + 1, k, i, j); // Undo
                        }
                    }
                }
            }
        }

        // Make the best move
        if (best_move_start_row != -1) {
            make_move(best_move_start_row, best_move_start_col, best_move_end_row, best_move_end_col);
            print_board();
        }
    }

    return 0;
}