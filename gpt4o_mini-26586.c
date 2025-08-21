//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Enumerating piece types for better readability
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} PieceType;

// Structure to represent each piece
typedef struct {
    PieceType type;
    char color; // 'W' for white, 'B' for black
} Piece;

// Structure to represent the chessboard
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function to initialize the chess board
void initializeBoard(ChessBoard* chessboard) {
    char init_board[BOARD_SIZE][BOARD_SIZE] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessboard->board[i][j].color = (init_board[i][j] >= 'A' && init_board[i][j] <= 'Z') ? 'W' : 'B';
            chessboard->board[i][j].type = EMPTY;

            if (init_board[i][j] != ' ') {
                switch (init_board[i][j]) {
                    case 'P': chessboard->board[i][j].type = PAWN; break;
                    case 'R': chessboard->board[i][j].type = ROOK; break;
                    case 'N': chessboard->board[i][j].type = KNIGHT; break;
                    case 'B': chessboard->board[i][j].type = BISHOP; break;
                    case 'Q': chessboard->board[i][j].type = QUEEN; break;
                    case 'K': chessboard->board[i][j].type = KING; break;
                    case 'p': chessboard->board[i][j].type = PAWN; break;
                    case 'r': chessboard->board[i][j].type = ROOK; break;
                    case 'n': chessboard->board[i][j].type = KNIGHT; break;
                    case 'b': chessboard->board[i][j].type = BISHOP; break;
                    case 'q': chessboard->board[i][j].type = QUEEN; break;
                    case 'k': chessboard->board[i][j].type = KING; break;
                }
            }
        }
    }
}

// Function to print the current state of the chess board
void printBoard(const ChessBoard* chessboard) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessboard->board[i][j].type == EMPTY) {
                printf(" .");
            } else {
                printf(" %c", (chessboard->board[i][j].color == 'W') ? 
                            (chessboard->board[i][j].type + 'A' - 1) : 
                            (chessboard->board[i][j].type + 'a' - 1));
            }
        }
        printf("\n");
    }
}

// Function to convert algebraic notation to board indices
int alphaToIndex(char column) {
    return column - 'a';
}

int rankToIndex(int rank) {
    return BOARD_SIZE - rank;
}

// Function to make a move on the board
int makeMove(ChessBoard* chessboard, const char* move) {
    if (strlen(move) != 4) {
        return 0; // Invalid move length
    }

    int fromRank = rankToIndex(move[1] - '0');
    int fromFile = alphaToIndex(move[0]);
    int toRank = rankToIndex(move[3] - '0');
    int toFile = alphaToIndex(move[2]);

    // Check if the move is valid
    if (fromFile < 0 || fromFile >= BOARD_SIZE || 
        fromRank < 0 || fromRank >= BOARD_SIZE || 
        toFile < 0 || toFile >= BOARD_SIZE || 
        toRank < 0 || toRank >= BOARD_SIZE) {
        return 0; // Move out of bounds
    }
    
    // Simple move: just move the piece, no rule checks yet
    chessboard->board[toRank][toFile] = chessboard->board[fromRank][fromFile];
    chessboard->board[fromRank][fromFile].type = EMPTY;
    return 1; // Move made
}

// Main function to run the chess engine
int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);

    char move[5];
    while (1) {
        printBoard(&chessboard);
        printf("Enter your move (ex: e2 e4): ");
        fgets(move, sizeof(move), stdin);
        // Remove newline character
        move[strcspn(move, "\n")] = 0;
        
        // Making the move
        if (!makeMove(&chessboard, move)) {
            printf("Invalid move. Please try again.\n");
        }
    }

    return 0;
}