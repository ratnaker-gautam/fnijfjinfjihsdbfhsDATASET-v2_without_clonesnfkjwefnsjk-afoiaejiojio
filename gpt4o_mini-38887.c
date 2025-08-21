//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY '.'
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

char board[SIZE][SIZE];

// Function to initialize the chess board
void init_board() {
    const char *initial_setup[SIZE] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "........",
        "........",
        "........",
        "........",
        "pppppppp",
        "rnbqkbnr"
    };
    
    for (int i = 0; i < SIZE; i++) {
        strncpy(board[i], initial_setup[i], SIZE);
    }
}

// Function to print the board
void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +-----------------+\n");
}

// Function to check if a coordinate is within the bounds of the board
int is_in_bounds(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

// Function to make a move on the board
int move_piece(int from_x, int from_y, int to_x, int to_y) {
    if (!is_in_bounds(from_x, from_y) || !is_in_bounds(to_x, to_y)) {
        printf("Move out of bounds!\n");
        return 0;
    }
    
    char piece = board[from_x][from_y];
    if (piece == EMPTY) {
        printf("No piece at the starting position.\n");
        return 0;
    }

    if (piece >= 'A' && piece <= 'Z' && board[to_x][to_y] >= 'A' && board[to_x][to_y] <= 'Z') {
        printf("Cannot capture your own piece.\n");
        return 0;
    }

    // Move the piece
    board[to_x][to_y] = piece;
    board[from_x][from_y] = EMPTY;
    return 1;
}

// Function to parse user move
void parse_move(char *input) {
    int from_x, from_y, to_x, to_y;
    from_x = 8 - (input[1] - '0'); // Convert rank
    from_y = input[0] - 'a';        // Convert file
    to_x = 8 - (input[4] - '0');   // Convert rank
    to_y = input[3] - 'a';          // Convert file

    if (move_piece(from_x, from_y, to_x, to_y)) {
        printf("Moved %c from %s to %s\n", board[to_x][to_y], input, input + 3);
    } else {
        printf("Invalid move: %s\n", input);
    }
}

int main() {
    init_board();
    char input[6]; // For moves like e2-e4

    while (1) {
        print_board();
        printf("Enter your move (e.g., e2-e4), or 'quit' to exit: ");
        fgets(input, sizeof(input), stdin);
        
        if (strncmp(input, "quit", 4) == 0) {
            break;
        }
        
        if (strlen(input) < 5) {
            printf("Invalid move format. Use 'e2-e4'\n");
            continue;
        }
        parse_move(input);
    }

    return 0;
}