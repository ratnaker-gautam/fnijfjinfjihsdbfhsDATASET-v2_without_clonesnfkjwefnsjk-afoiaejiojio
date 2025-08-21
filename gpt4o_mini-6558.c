//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chessboard) {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' },
        { 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P' },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { 'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p' },
        { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' }
    };

    memcpy(chessboard->board, initial, sizeof(initial));
}

void print_board(const ChessBoard *chessboard) {
    printf("   a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessboard->board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

int is_valid_move(char piece, int start_row, int start_col, int end_row, int end_col, const ChessBoard *chessboard) {
    // Placeholder for complex movement logic. Each piece requires its own movement validation.
    if (chessboard->board[end_row][end_col] == EMPTY) {
        return 1; // Simplified, a move is valid if the destination is empty.
    }
    return 0;
}

void make_move(ChessBoard *chessboard, int start_row, int start_col, int end_row, int end_col) {
    chessboard->board[end_row][end_col] = chessboard->board[start_row][start_col];
    chessboard->board[start_row][start_col] = EMPTY;
}

void get_move(int *start_row, int *start_col, int *end_row, int *end_col) {
    char start[3], end[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", start, end);
    
    *start_col = start[0] - 'a';
    *start_row = 8 - (start[1] - '0');
    *end_col = end[0] - 'a';
    *end_row = 8 - (end[1] - '0');
}

void simple_ai_move(ChessBoard *chessboard) {
    // A simple AI that just makes a random move
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = chessboard->board[i][j];
            if (piece >= 'a' && piece <= 'z') { // AI plays as black
                for (int newRow = 0; newRow < BOARD_SIZE; newRow++) {
                    for (int newCol = 0; newCol < BOARD_SIZE; newCol++) {
                        if (is_valid_move(piece, i, j, newRow, newCol, chessboard)) {
                            make_move(chessboard, i, j, newRow, newCol);
                            printf("AI moved: %c%d to %c%d\n", 'a' + j, 8 - i, 'a' + newCol, 8 - newRow);
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessBoard chessboard;
    
    initialize_board(&chessboard);

    while (1) {
        print_board(&chessboard);
        
        int start_row, start_col, end_row, end_col;
        get_move(&start_row, &start_col, &end_row, &end_col);
        
        char piece = chessboard.board[start_row][start_col];

        if (is_valid_move(piece, start_row, start_col, end_row, end_col, &chessboard)) {
            make_move(&chessboard, start_row, start_col, end_row, end_col);
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }

        // Simple AI move after player's turn
        simple_ai_move(&chessboard);
    }

    return 0;
}