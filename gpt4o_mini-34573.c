//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

void init_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'b'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'r'; // Red pieces
                } else {
                    board[i][j] = '.'; // Empty
                }
            } else {
                board[i][j] = ' '; // Invalid square
            }
        }
    }
}

void print_board(char board[SIZE][SIZE]) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1); // Print row number
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[SIZE][SIZE], int from_row, int from_col, int to_row, int to_col, char player) {
    // Check within bounds
    if (to_row < 0 || to_row >= SIZE || to_col < 0 || to_col >= SIZE) return 0;
    if (board[to_row][to_col] != '.') return 0; // Target square must be empty

    // Normal move
    if (abs(from_row - to_row) == 1 && abs(from_col - to_col) == 1) {
        return board[from_row][from_col] == player; // Must be player piece
    }

    // Capture move
    if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
        int middle_row = (from_row + to_row) / 2;
        int middle_col = (from_col + to_col) / 2;
        if (board[middle_row][middle_col] != '.' && board[middle_row][middle_col] != player) {
            return 1; // Valid capture
        }
    }
    return 0; // Invalid move
}

void make_move(char board[SIZE][SIZE], int from_row, int from_col, int to_row, int to_col) {
    char captured_piece = '.';
    if (abs(from_row - to_row) == 2) {
        int middle_row = (from_row + to_row) / 2;
        int middle_col = (from_col + to_col) / 2;
        board[middle_row][middle_col] = '.'; // Remove captured piece
    }
    board[to_row][to_col] = board[from_row][from_col]; // Move piece
    board[from_row][from_col] = '.'; // Remove piece from old location
}

int main() {
    char board[SIZE][SIZE];
    init_board(board);
    char current_player = 'r';
    
    while (1) {
        print_board(board);
        printf("Player %c's turn. Enter move (e.g., 'A3 B4'): ", current_player);
        
        char from_col_char, to_col_char;
        int from_row, to_row;
        scanf(" %c%d %c%d", &from_col_char, &from_row, &to_col_char, &to_row);
        
        int from_col = from_col_char - 'A';
        int to_col = to_col_char - 'A';
        from_row -= 1;
        to_row -= 1;

        if (is_valid_move(board, from_row, from_col, to_row, to_col, current_player)) {
            make_move(board, from_row, from_col, to_row, to_col);
            current_player = (current_player == 'r') ? 'b' : 'r'; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}