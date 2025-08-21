//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Enum for the pieces
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

typedef struct {
    Piece piece;
    int color; // 0 for white, 1 for black
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chessboard
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = EMPTY;
            board[i][j].color = -1;
        }
    }

    // Set up pawns
    for (int j = 0; j < BOARD_SIZE; j++) {
        board[1][j].piece = PAWN;
        board[1][j].color = 0; // White
        board[6][j].piece = PAWN;
        board[6][j].color = 1; // Black
    }

    // Set up other pieces
    int setup[][8] = {
        {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK},
        {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK}
    };
    for (int j = 0; j < BOARD_SIZE; j++) {
        board[0][j].piece = setup[0][j];
        board[0][j].color = 0; // White
        board[7][j].piece = setup[1][j];
        board[7][j].color = 1; // Black
    }
}

// Function to print the chessboard
void print_board() {
    const char *pieces[] = {" ", "P", "N", "B", "R", "Q", "K"};
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char symbol = pieces[board[i][j].piece][0];
            if (board[i][j].color == 1) {
                symbol = tolower(symbol); // lowercase for black pieces
            }
            printf("%c ", symbol);
        }
        printf("\n");
    }
}

// Simple evaluation function for AI
int evaluate_board() {
    int value = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].piece != EMPTY) {
                value += (board[i][j].color == 0) ? 1 : -1;
            }
        }
    }
    return value;
}

// Very simple AI move function: Randomly moves a piece
void ai_move() {
    int from_row, from_col, to_row, to_col;
    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;
    } while (board[from_row][from_col].color != 1 || board[to_row][to_col].piece != EMPTY);
    
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col].piece = EMPTY;
    board[from_row][from_col].color = -1; // mark as empty
}

// Main function to run the chess game
int main() {
    initialize_board();
    print_board();

    while (1) {
        printf("Your move (use format 'row_from col_from row_to col_to'): ");
        int row_from, col_from, row_to, col_to;
        scanf("%d %d %d %d", &row_from, &col_from, &row_to, &col_to);

        // Execute the player's move
        if (board[row_from][col_from].color == 0 && board[row_to][col_to].piece == EMPTY) {
            board[row_to][col_to] = board[row_from][col_from];
            board[row_from][col_from].piece = EMPTY;
            board[row_from][col_from].color = -1; // mark as empty
        }

        print_board();

        // AI makes its move
        ai_move();
        print_board();
    }
    
    return 0;
}