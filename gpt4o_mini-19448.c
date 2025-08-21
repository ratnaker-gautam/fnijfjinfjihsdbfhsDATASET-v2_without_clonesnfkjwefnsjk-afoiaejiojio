//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Constants for the board size
#define BOARD_SIZE 8

// Piece type enumeration
typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;

typedef struct {
    Piece type;
    int color; // 0 for white, 1 for black
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initialize_board() {
    // Positioning pawns
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[1][i].type = PAWN;
        board[1][i].color = 0; // White pawns
        board[6][i].type = PAWN;
        board[6][i].color = 1; // Black pawns
    }

    // Positioning major pieces
    Piece pieces[] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[0][i].type = pieces[i];
        board[0][i].color = 0; // White pieces
        board[7][i].type = pieces[i];
        board[7][i].color = 1; // Black pieces
    }

    // Initialize empty squares
    for (int i = 2; i < 6; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j].type = EMPTY;
        }
    }
}

// Function to print the board
void print_board() {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            switch (board[i][j].type) {
                case PAWN: printf(" P "); break;
                case KNIGHT: printf(" N "); break;
                case BISHOP: printf(" B "); break;
                case ROOK: printf(" R "); break;
                case QUEEN: printf(" Q "); break;
                case KING: printf(" K "); break;
                default: printf(" . "); break;
            }
        }
        printf("|\n");
    }
    printf(" +----------------+\n\n");
}

// Function to convert user input to board coordinates
void convert_input(const char *input, int *x, int *y) {
    if (strlen(input) == 2) {
        *x = input[1] - '1';
        *y = tolower(input[0]) - 'a';
    }
}

// Function to make a move
int make_move(char *input) {
    int from_x, from_y, to_x, to_y;
    char from[3], to[3];
    strncpy(from, input, 2);
    strncpy(to, input + 2, 2);
    convert_input(from, &from_x, &from_y);
    convert_input(to, &to_x, &to_y);

    if (from_x < 0 || from_x >= BOARD_SIZE || from_y < 0 || from_y >= BOARD_SIZE ||
        to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
        printf("Invalid move. Out of bounds!\n");
        return 0;
    }

    Square *from_square = &board[from_x][from_y];
    Square *to_square = &board[to_x][to_y];

    // Basic move validation
    if (from_square->type == EMPTY) {
        printf("Invalid move. No piece at from position!\n");
        return 0;
    }

    if (to_square->color == from_square->color) {
        printf("Invalid move. Cannot capture your own piece!\n");
        return 0;
    }

    // Move the piece
    to_square->type = from_square->type;
    to_square->color = from_square->color;
    from_square->type = EMPTY;

    return 1;
}

// Main function
int main() {
    initialize_board();
    print_board();

    char move[5];
    while (1) {
        printf("Enter your move (e.g. e2e4): ");
        scanf("%s", move);
        if (strcmp(move, "exit") == 0) {
            break; // Exit the loop
        }
        if (make_move(move)) {
            print_board(); // Print the board after a valid move
        }
    }

    printf("Goodbye!\n");
    return 0;
}