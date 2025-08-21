//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define WHITE_Piece 'W'
#define BLACK_Piece 'B'
#define WHITE_KING 'W'
#define BLACK_KING 'K'

char board[8][8] = {
    {' ', 'B', ' ', 'B', ' ', 'B', ' ', 'B'},
    {'B', ' ', 'B', ' ', 'B', ' ', 'B', ' '},
    {' ', 'B', ' ', 'B', ' ', 'B', ' ', 'B'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'W', ' ', 'W', ' ', 'W', ' ', 'W', ' '},
    {' ', 'W', ' ', 'W', ' ', 'W', ' ', 'W'},
    {'W', ' ', 'W', ' ', 'W', ' ', 'W', ' '}
};

void print_board() {
    printf("   0 1 2 3 4 5 6 7\n");
    printf("  +----------------\n");
    for (int row = 0; row < 8; row++) {
        printf("%d| ", row);
        for (int col = 0; col < 8; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col, char player_piece) {
    if (end_row < 0 || end_row >= 8 || end_col < 0 || end_col >= 8 ) 
        return 0; // Out of bounds
    
    char target = board[end_row][end_col];
    
    // Check if destination is empty
    if (target != EMPTY) 
        return 0; // Not a valid move

    // Check the difference in coordinates
    int row_diff = end_row - start_row;
    int col_diff = end_col - start_col;
    
    // Regular move (1 square diagonally)
    if (abs(row_diff) == 1 && abs(col_diff) == 1) 
        return 1;
    
    // Capture move (2 squares diagonally)
    if (abs(row_diff) == 2 && abs(col_diff) == 2) {
        int middle_row = (start_row + end_row) / 2;
        int middle_col = (start_col + end_col) / 2;
        
        char middle_piece = board[middle_row][middle_col];
        
        // Check if the middle piece belongs to the opponent
        if ((player_piece == WHITE_Piece && middle_piece == BLACK_Piece) || 
            (player_piece == BLACK_Piece && middle_piece == WHITE_Piece)) {
            return 1; // Valid capture
        }
    }
    
    return 0; // Not a valid move
}

void make_move(int start_row, int start_col, int end_row, int end_col) {
    board[end_row][end_col] = board[start_row][start_col];
    board[start_row][start_col] = EMPTY;
    
    // Capture logic
    if (abs(end_row - start_row) == 2) {
        int middle_row = (start_row + end_row) / 2;
        int middle_col = (start_col + end_col) / 2;
        board[middle_row][middle_col] = EMPTY; // Remove captured piece
    }
}

void play_game() {
    int start_row, start_col, end_row, end_col;
    char current_player = WHITE_Piece;
    
    while (1) {
        print_board();
        printf("Player %c's turn. Enter move (start_row start_col end_row end_col): ", current_player);
        scanf("%d %d %d %d", &start_row, &start_col, &end_row, &end_col);
        
        if (is_valid_move(start_row, start_col, end_row, end_col, current_player)) {
            make_move(start_row, start_col, end_row, end_col);
            current_player = (current_player == WHITE_Piece) ? BLACK_Piece : WHITE_Piece;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    play_game();
    return 0;
}