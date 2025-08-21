//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;

typedef struct {
    PieceType type;
    bool is_white;
} Piece;

typedef struct {
    Piece *board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *board) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board->board[row][col] = NULL;
        }
    }

    // Setup pawns
    for (int col = 0; col < BOARD_SIZE; col++) {
        board->board[1][col] = malloc(sizeof(Piece));
        board->board[1][col]->type = PAWN;
        board->board[1][col]->is_white = true;

        board->board[6][col] = malloc(sizeof(Piece));
        board->board[6][col]->type = PAWN;
        board->board[6][col]->is_white = false;
    }

    // Setup other pieces
    PieceType setup[] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };
    for (int col = 0; col < BOARD_SIZE; col++) {
        board->board[0][col] = malloc(sizeof(Piece));
        board->board[0][col]->type = setup[col];
        board->board[0][col]->is_white = true;

        board->board[7][col] = malloc(sizeof(Piece));
        board->board[7][col]->type = setup[col];
        board->board[7][col]->is_white = false;
    }
}

void print_board(ChessBoard *board) {
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board->board[row][col] == NULL) {
                printf(". ");
            } else {
                Piece *piece = board->board[row][col];
                char symbol = piece->is_white ? 'W' : 'B';
                switch (piece->type) {
                    case PAWN:   printf("%c ", symbol); break;
                    case KNIGHT: printf("%cN ", symbol); break;
                    case BISHOP: printf("%cB ", symbol); break;
                    case ROOK:   printf("%cR ", symbol); break;
                    case QUEEN:  printf("%cQ ", symbol); break;
                    case KING:   printf("%cK ", symbol); break;
                    default:     printf("? ");
                }
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

void free_board(ChessBoard *board) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            free(board->board[row][col]);
            board->board[row][col] = NULL;
        }
    }
}

bool is_valid_move(ChessBoard *board, int start_row, int start_col, int end_row, int end_col) {
    Piece *moving_piece = board->board[start_row][start_col];
    if (moving_piece == NULL) return false;

    // Simple movement validation (ignores complex chess rules)
    if (abs(start_row - end_row) <= 1 && abs(start_col - end_col) <= 1) {
        return true; // For simplification, a piece can move one square
    }
    return false;
}

void make_move(ChessBoard *board, int start_row, int start_col, int end_row, int end_col) {
    Piece *moving_piece = board->board[start_row][start_col];
    if (is_valid_move(board, start_row, start_col, end_row, end_col)) {
        board->board[end_row][end_col] = moving_piece;
        board->board[start_row][start_col] = NULL;
        printf("Moved piece from (%d, %d) to (%d, %d)\n", start_row + 1, start_col + 1, end_row + 1, end_col + 1);
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard board;
    initialize_board(&board);
    print_board(&board);

    // Sample moves
    make_move(&board, 1, 0, 2, 0); // Move a pawn
    print_board(&board);
    make_move(&board, 0, 1, 2, 1); // Invalid move (for simplification)
    print_board(&board);

    free_board(&board);
    return 0;
}