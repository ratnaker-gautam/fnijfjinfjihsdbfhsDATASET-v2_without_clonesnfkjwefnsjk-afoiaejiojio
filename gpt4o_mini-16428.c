//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'b'; // black pieces
                } else if (i > 4) {
                    board[i][j] = 'r'; // red pieces
                } else {
                    board[i][j] = '.'; // empty space
                }
            } else {
                board[i][j] = ' '; // non-playable space
            }
        }
    }
}

void display_board() {
    printf("  a b c d e f g h\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_row, int from_col, int to_row, int to_col, char player) {
    if (to_row < 0 || to_row >= SIZE || to_col < 0 || to_col >= SIZE) return 0;
    if (board[to_row][to_col] != '.') return 0;
    
    if (player == 'r') {
        if (from_row - to_row == 1 && abs(from_col - to_col) == 1) return 1; // simple move
        if (from_row - to_row == 2 && abs(from_col - to_col) == 2 && 
            board[(from_row + to_row) / 2][(from_col + to_col) / 2] == 'b') return 1; // jump
    } else if (player == 'b') {
        if (to_row - from_row == 1 && abs(from_col - to_col) == 1) return 1; // simple move
        if (to_row - from_row == 2 && abs(from_col - to_col) == 2 && 
            board[(from_row + to_row) / 2][(from_col + to_col) / 2] == 'r') return 1; // jump
    }
    
    return 0;
}

void make_move(int from_row, int from_col, int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = '.';
    
    // Check for jump
    if (abs(from_row - to_row) == 2) {
        int jumped_row = (from_row + to_row) / 2;
        int jumped_col = (from_col + to_col) / 2;
        board[jumped_row][jumped_col] = '.';
    }
}

int main() {
    initialize_board();
    display_board();

    char current_player = 'r';
    int from_row, from_col, to_row, to_col;

    while (1) {
        printf("Player %c's turn. Enter move (e.g., 2 a 3 b): ", current_player);
        char from_col_input, to_col_input;
        scanf("%d %c %d %c", &from_row, &from_col_input, &to_row, &to_col_input);
        
        from_row--;
        from_col = from_col_input - 'a';
        to_row--;
        to_col = to_col_input - 'a';

        if (is_valid_move(from_row, from_col, to_row, to_col, current_player)) {
            make_move(from_row, from_col, to_row, to_col);
            display_board();
            current_player = (current_player == 'r') ? 'b' : 'r'; // switch players
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}