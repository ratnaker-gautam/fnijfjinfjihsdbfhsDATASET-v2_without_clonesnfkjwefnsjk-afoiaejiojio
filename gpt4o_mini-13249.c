//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE_PAWN 'P'
#define BLACK_PAWN 'p'
#define WHITE_ROOK 'R'
#define BLACK_ROOK 'r'
#define WHITE_KNIGHT 'N'
#define BLACK_KNIGHT 'n'
#define WHITE_BISHOP 'B'
#define BLACK_BISHOP 'b'
#define WHITE_QUEEN 'Q'
#define BLACK_QUEEN 'q'
#define WHITE_KING 'K'
#define BLACK_KING 'k'

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    const char *initial_setup[BOARD_SIZE] = {
        "rnbqkbnr", // black pieces
        "pppppppp", // black pawns
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP", // white pawns
        "RNBQKBNR"  // white pieces
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initial_setup[i][j];
        }
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    // Basic validation (more complex logic can be added later)
    if (to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (board[from_x][from_y] == EMPTY) {
        return 0; // No piece at source
    }
    if (board[to_x][to_y] != EMPTY && 
        ((board[from_x][from_y] >= 'A' && board[to_x][to_y] >= 'A') || 
         (board[from_x][from_y] <= 'Z' && board[to_x][to_y] <= 'Z'))) {
        return 0; // Can't capture own piece
    }
    return 1;
}

void move_piece(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = EMPTY;
}

void parse_move(char *move) {
    int from_x = 8 - (move[1] - '0'); // Calculate row from input (1-8)
    int from_y = move[0] - 'a';        // Calculate column from input (a-h)
    int to_x = 8 - (move[3] - '0');    // Calculate destination row
    int to_y = move[2] - 'a';           // Calculate destination column

    if (is_valid_move(from_x, from_y, to_x, to_y)) {
        move_piece(from_x, from_y, to_x, to_y);
    } else {
        printf("Invalid move! Try again\n");
    }
}

int main() {
    char move[5]; // Buffer for move input
    int turn = 0; // 0 for white, 1 for black

    initialize_board();
    print_board();

    while (1) {
        printf("Player %d, enter your move (e.g., e2 e4): ", turn + 1);
        fgets(move, sizeof(move), stdin);

        if (strlen(move) < 5) {
            printf("Invalid input! Please use the format 'e2 e4'.\n");
            continue;
        }

        parse_move(move);
        print_board();
        turn = !turn; // Switch turns
    }
    
    return 0;
}