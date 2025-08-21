//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Chess piece representation
typedef struct {
    char piece; // piece character
    int color;  // 0 for white, 1 for black
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

// Initializes the chessboard with pieces
void initialize_board() {
    const char *initial_pieces = "rnbqkbnr";
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = (Square){'p', 0}; // White pawns
        board[6][i] = (Square){'P', 1}; // Black pawns
        board[0][i] = (Square){initial_pieces[i], 0}; // White pieces
        board[7][i] = (Square){initial_pieces[i] + 'A' - 'a', 1}; // Black pieces
    }

    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = (Square){'.', -1}; // Empty squares
        }
    }
}

// Prints the chessboard to the console
void print_board() {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].piece);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

// Converts from algebraic notation to board indices
int algebraic_to_index(char file, char rank, int *x, int *y) {
    *x = rank - '1';
    *y = file - 'a';
    return (*x >= 0 && *x < BOARD_SIZE && *y >= 0 && *y < BOARD_SIZE) ? 1 : 0;
}

// Checks if a move is valid (basic validation)
int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    return board[from_x][from_y].piece != '.' && (from_x != to_x || from_y != to_y);
}

// Moves a piece from one square to another
void move_piece(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = (Square){'.', -1}; // Make the source square empty
}

// Main game loop
void play_game() {
    char from[3], to[3];
    int turn = 0; // 0 for white, 1 for black
    while (1) {
        printf("Player %d's turn (%s): Enter move (e.g., e2 e4): ", turn + 1, turn == 0 ? "White" : "Black");
        fgets(from, 3, stdin);
        fgets(to, 3, stdin);
        
        int from_x, from_y, to_x, to_y;
        if (!algebraic_to_index(from[0], from[1], &from_x, &from_y) || !algebraic_to_index(to[0], to[1], &to_x, &to_y)) {
            printf("Invalid input!\n");
            continue;
        }

        // Validate and make the move
        if (is_valid_move(from_x, from_y, to_x, to_y)) {
            move_piece(from_x, from_y, to_x, to_y);
            print_board();
            turn = 1 - turn; // Switch turns
        } else {
            printf("Invalid move!\n");
        }
    }
}

int main() {
    printf("Welcome to the Simple Command-Line Chess Game!\n");
    initialize_board();
    print_board();
    play_game();
    return 0;
}