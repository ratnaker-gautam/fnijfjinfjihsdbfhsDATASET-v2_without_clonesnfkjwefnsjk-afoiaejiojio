//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *cb) {
    const char *init_row1 = "RNBQKBNR";
    const char *init_row2 = "PPPPPPPP";
    const char *init_row7 = "pppppppp";
    const char *init_row8 = "rnbqkbnr";

    for (int i = 0; i < BOARD_SIZE; i++) {
        cb->board[0][i] = init_row1[i];
        cb->board[1][i] = init_row2[i];
        cb->board[6][i] = init_row7[i];
        cb->board[7][i] = init_row8[i];
    }
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            cb->board[i][j] = EMPTY;
        }
    }
}

void print_board(ChessBoard *cb) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char piece, int start_row, int start_col, int end_row, int end_col) {
    // For simplicity, let's just consider a few basic moves; to be expanded
    if (piece == WHITE || piece == BLACK) {
        if (start_col == end_col && (end_row == start_row + 1 || end_row == start_row - 1)) 
            return 1; // Simple forward move
    }
    return 0;
}

void make_move(ChessBoard *cb, int start_row, int start_col, int end_row, int end_col) {
    char piece = cb->board[start_row][start_col];
    cb->board[end_row][end_col] = piece;
    cb->board[start_row][start_col] = EMPTY;
}

int select_ai_move(ChessBoard *cb) {
    // Very basic AI: looking for the first valid piece and moving it
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            char piece = cb->board[row][col];
            if (piece == BLACK) {
                for (int new_row = 0; new_row < BOARD_SIZE; new_row++) {
                    for (int new_col = 0; new_col < BOARD_SIZE; new_col++) {
                        if (is_valid_move(piece, row, col, new_row, new_col)) {
                            printf("AI Move: %c%d to %c%d\n", 'a' + col, 8 - row, 'a' + new_col, 8 - new_row);
                            return row * BOARD_SIZE + col; // Returning the index of the piece moved
                        }
                    }
                }
            }
        }
    }
    return -1;
}

int main() {
    ChessBoard chess;
    initialize_board(&chess);
    
    while (1) {
        print_board(&chess);
        char input[5];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, 5, stdin);
        
        int start_col = input[0] - 'a';
        int start_row = 8 - (input[1] - '0');
        int end_col = input[3] - 'a';
        int end_row = 8 - (input[4] - '0');

        if (is_valid_move(chess.board[start_row][start_col], start_row, start_col, end_row, end_col)) {
            make_move(&chess, start_row, start_col, end_row, end_col);
        } else {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // AI's turn
        int ai_move = select_ai_move(&chess);
        // Implement AI's move operation as needed in the future...

    }

    return 0;
}