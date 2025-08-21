//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Define Chess Piece Types
typedef enum {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} Piece;

typedef struct {
    Piece type;
    int color; // 0 for white, 1 for black
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initialize_board() {
    // Empty squares
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = EMPTY;
            board[i][j].color = -1; // No color
        }
    }

    // Setup pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = PAWN;
        board[1][i].color = 0; // White
        board[6][i].type = PAWN;
        board[6][i].color = 1; // Black
    }

    // Setup rooks
    board[0][0].type = ROOK; board[0][0].color = 0;
    board[0][7].type = ROOK; board[0][7].color = 0;
    board[7][0].type = ROOK; board[7][0].color = 1;
    board[7][7].type = ROOK; board[7][7].color = 1;

    // Setup knights
    board[0][1].type = KNIGHT; board[0][1].color = 0;
    board[0][6].type = KNIGHT; board[0][6].color = 0;
    board[7][1].type = KNIGHT; board[7][1].color = 1;
    board[7][6].type = KNIGHT; board[7][6].color = 1;

    // Setup bishops
    board[0][2].type = BISHOP; board[0][2].color = 0;
    board[0][5].type = BISHOP; board[0][5].color = 0;
    board[7][2].type = BISHOP; board[7][2].color = 1;
    board[7][5].type = BISHOP; board[7][5].color = 1;

    // Setup queens
    board[0][3].type = QUEEN; board[0][3].color = 0;
    board[7][3].type = QUEEN; board[7][3].color = 1;

    // Setup kings
    board[0][4].type = KING; board[0][4].color = 0;
    board[7][4].type = KING; board[7][4].color = 1;
}

// Function to print the chess board
void print_board() {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d | ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].type) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("P "); break;
                case ROOK: printf("R "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case QUEEN: printf("Q "); break;
                case KING: printf("K "); break;
            }
        }
        printf("\n");
    }
    printf("   A B C D E F G H\n");
}

// Check if the move is valid (basic implementation)
int is_valid_move(int from_row, int from_col, int to_row, int to_col) {
    Square from_square = board[from_row][from_col];
    Square to_square = board[to_row][to_col];

    if (to_square.color == from_square.color) {
        return 0; // Can't capture own piece
    }

    // Add more complex rules here later...

    return 1; // Basic allowance for moves
}

// Main game loop
void play_game() {
    int current_player = 0;
    while (1) {
        print_board();
        printf("Player %d's turn (Enter move as 'A2 A3'): ", current_player + 1);
        char move[10];
        fgets(move, sizeof(move), stdin);
        
        char from_col_char = move[0];
        int from_row = move[1] - '1';
        char to_col_char = move[3];
        int to_row = move[4] - '1';

        int from_col = from_col_char - 'A';
        int to_col = to_col_char - 'A';

        if (is_valid_move(from_row, from_col, to_row, to_col)) {
            // Move piece
            board[to_row][to_col] = board[from_row][from_col];
            board[from_row][from_col].type = EMPTY;
            board[from_row][from_col].color = -1; // Set old position empty
            current_player = (current_player + 1) % 2; // Switch players
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int main() {
    initialize_board();
    play_game();
    return 0;
}