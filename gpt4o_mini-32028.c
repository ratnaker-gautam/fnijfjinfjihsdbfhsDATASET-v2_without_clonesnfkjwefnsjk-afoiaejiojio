//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WHITE, BLACK } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chessboard) {
    memset(chessboard->board, EMPTY, sizeof(chessboard->board));
    
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[1][i] = WHITE; // White pawns
        chessboard->board[6][i] = BLACK; // Black pawns
    }
    
    // Place other pieces
    chessboard->board[0][0] = chessboard->board[0][7] = WHITE; // Rooks
    chessboard->board[0][1] = chessboard->board[0][6] = WHITE; // Knights
    chessboard->board[0][2] = chessboard->board[0][5] = WHITE; // Bishops
    chessboard->board[0][3] = WHITE; // Queen
    chessboard->board[0][4] = WHITE; // King

    chessboard->board[7][0] = chessboard->board[7][7] = BLACK; // Rooks
    chessboard->board[7][1] = chessboard->board[7][6] = BLACK; // Knights
    chessboard->board[7][2] = chessboard->board[7][5] = BLACK; // Bishops
    chessboard->board[7][3] = BLACK; // Queen
    chessboard->board[7][4] = BLACK; // King
}

void print_board(const ChessBoard *chessboard) {
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            switch (chessboard->board[row][col]) {
                case EMPTY: printf(". "); break;
                case WHITE: printf("W "); break;
                case BLACK: printf("B "); break;
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col, ChessBoard *chessboard) {
    // Basic validity checks (no rule enforcement)
    if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 || start_col >= BOARD_SIZE ||
        end_row < 0 || end_row >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return 0;
    }
    if (chessboard->board[start_row][start_col] == EMPTY) {
        return 0;
    }
    if (chessboard->board[end_row][end_col] != EMPTY &&
        chessboard->board[end_row][end_col] == chessboard->board[start_row][start_col]) {
        return 0; // Can't move to own piece
    }
    return 1;
}

void make_move(int start_row, int start_col, int end_row, int end_col, ChessBoard *chessboard) {
    chessboard->board[end_row][end_col] = chessboard->board[start_row][start_col];
    chessboard->board[start_row][start_col] = EMPTY;
}

void user_turn(ChessBoard *chessboard) {
    char move[5];
    printf("Enter your move (e.g., e2 e4): ");
    fgets(move, sizeof(move), stdin);
    int start_col = move[0] - 'a';
    int start_row = move[1] - '1';
    int end_col = move[3] - 'a';
    int end_row = move[4] - '1';

    if (is_valid_move(start_row, start_col, end_row, end_col, chessboard)) {
        make_move(start_row, start_col, end_row, end_col, chessboard);
    } else {
        printf("Invalid move. Try again.\n");
    }
}

int main() {
    ChessBoard chessboard;
    initialize_board(&chessboard);
    
    while (1) {
        print_board(&chessboard);
        user_turn(&chessboard);
    }
    
    return 0;
}