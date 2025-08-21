//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN_W, PAWN_B } Piece;

const char *piece_symbols[] = { ".", "P", "p" };

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chess_board) {
    // Initialize empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chess_board->board[i][j] = EMPTY;
        }
    }

    // Place Pawns
    for (int j = 0; j < BOARD_SIZE; j++) {
        chess_board->board[1][j] = PAWN_W; // White Pawns
        chess_board->board[6][j] = PAWN_B; // Black Pawns
    }
}

void print_board(const ChessBoard *chess_board) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s ", piece_symbols[chess_board->board[i][j]]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(ChessBoard *chess_board, int src_row, int src_col, int dest_row, int dest_col) {
    Piece piece = chess_board->board[src_row][src_col];
    
    if (piece == EMPTY || src_row == dest_row && src_col == dest_col) return 0; // Invalid

    if (piece == PAWN_W) {
        return (dest_col == src_col && dest_row == src_row + 1 && chess_board->board[dest_row][dest_col] == EMPTY) ||
               (dest_col == src_col && dest_row == src_row + 2 && src_row == 1 && chess_board->board[dest_row][dest_col] == EMPTY) ||
               (abs(dest_col - src_col) == 1 && dest_row == src_row + 1 && chess_board->board[dest_row][dest_col] == PAWN_B);
    }

    if (piece == PAWN_B) {
        return (dest_col == src_col && dest_row == src_row - 1 && chess_board->board[dest_row][dest_col] == EMPTY) ||
               (dest_col == src_col && dest_row == src_row - 2 && src_row == 6 && chess_board->board[dest_row][dest_col] == EMPTY) ||
               (abs(dest_col - src_col) == 1 && dest_row == src_row - 1 && chess_board->board[dest_row][dest_col] == PAWN_W);
    }

    return 0; // No valid moves found
}

void make_move(ChessBoard *chess_board, int src_row, int src_col, int dest_row, int dest_col) {
    chess_board->board[dest_row][dest_col] = chess_board->board[src_row][src_col];
    chess_board->board[src_row][src_col] = EMPTY;
}

void ai_move(ChessBoard *chess_board) {
    // Simple AI: Random move for demonstration
    srand(time(NULL));
    int src_row, src_col, dest_row, dest_col;
    
    while (1) {
        src_row = rand() % BOARD_SIZE;
        src_col = rand() % BOARD_SIZE;
        dest_row = src_row + (rand() % 3 - 1); // Random from -1 to +1
        dest_col = src_col + (rand() % 3 - 1);

        if (is_valid_move(chess_board, src_row, src_col, dest_row, dest_col)) {
            make_move(chess_board, src_row, src_col, dest_row, dest_col);
            break;
        }
    }
}

int main() {
    ChessBoard chess_board;
    initialize_board(&chess_board);

    int src_row, src_col, dest_row, dest_col;

    while (1) {
        print_board(&chess_board);

        // Human player move
        printf("Enter your move (src_row src_col dest_row dest_col): ");
        scanf("%d %d %d %d", &src_row, &src_col, &dest_row, &dest_col);
        
        if (is_valid_move(&chess_board, src_row, src_col, dest_row, dest_col)) {
            make_move(&chess_board, src_row, src_col, dest_row, dest_col);
        } else {
            printf("Invalid move. Try again.\n");
            continue;
        }

        ai_move(&chess_board);
    }

    return 0;
}