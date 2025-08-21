//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Enum to represent pieces
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

const char *piece_names[] = {" ", "P", "N", "B", "R", "Q", "K"};

// Struct to represent a square on the chess board
typedef struct {
    Piece piece;
    int color; // 1 for white, 0 for black
} Square;

// Chessboard represented as a 2D array
typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function to initialize the chess board with starting positions
void initialize_board(ChessBoard *chessboard) {
    memset(chessboard, 0, sizeof(ChessBoard));
    
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[1][i].piece = PAWN;
        chessboard->board[1][i].color = 0; // Black
        chessboard->board[6][i].piece = PAWN;
        chessboard->board[6][i].color = 1; // White
    }
    
    // Place other pieces
    int back_row[8] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[0][i].piece = back_row[i];
        chessboard->board[0][i].color = 0; // Black
        chessboard->board[7][i].piece = back_row[i];
        chessboard->board[7][i].color = 1; // White
    }
}

// Function to print the chess board
void print_board(const ChessBoard *chessboard) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s ", piece_names[chessboard->board[i][j].piece]);
        }
        printf("%d\n", 8 - i);
    }
    printf("  A B C D E F G H\n");
}

// Function to move a piece from one position to another
int move_piece(ChessBoard *chessboard, int start_x, int start_y, int end_x, int end_y) {
    Square *start_square = &chessboard->board[start_x][start_y];
    Square *end_square = &chessboard->board[end_x][end_y];

    // Check if the starting square has a piece
    if (start_square->piece == EMPTY) {
        printf("No piece at starting position!\n");
        return 0;
    }

    // Basic legality check: can’t move to a square occupied by your own piece
    if (end_square->color == start_square->color) {
        printf("Can't move to a square occupied by your own piece!\n");
        return 0;
    }

    // Move the piece
    end_square->piece = start_square->piece;
    end_square->color = start_square->color;
    start_square->piece = EMPTY;
    start_square->color = 0; // Reset color since the square is now empty

    return 1;
}

int main() {
    ChessBoard chessboard;
    initialize_board(&chessboard);
    print_board(&chessboard);

    char command[100];
    while (1) {
        printf("Enter your move (e.g. e2 e4) or 'exit' to quit: ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        char start[3], end[3];
        if (sscanf(command, "%s %s", start, end) != 2) {
            printf("Invalid input! Use the format 'e2 e4'.\n");
            continue;
        }

        // Convert chess notation to indices
        int start_x = 8 - (start[1] - '0');
        int start_y = (start[0] - 'a');
        int end_x = 8 - (end[1] - '0');
        int end_y = (end[0] - 'a');

        if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
            end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
            printf("Invalid move! Out of bounds.\n");
            continue;
        }

        if (move_piece(&chessboard, start_x, start_y, end_x, end_y)) {
            print_board(&chessboard);
        }
    }

    return 0;
}