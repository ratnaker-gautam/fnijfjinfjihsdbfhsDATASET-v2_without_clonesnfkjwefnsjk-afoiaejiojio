//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 128

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Player currentPlayer;
} GameState;

void initBoard(GameState *state) {
    // Initialize empty board
    memset(state->board, 0, sizeof(state->board));

    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        state->board[1][i] = (Piece){ PAWN, WHITE };
        state->board[6][i] = (Piece){ PAWN, BLACK };
    }

    // Place rooks
    state->board[0][0] = state->board[0][7] = (Piece){ ROOK, WHITE };
    state->board[7][0] = state->board[7][7] = (Piece){ ROOK, BLACK };

    // Place knights
    state->board[0][1] = state->board[0][6] = (Piece){ KNIGHT, WHITE };
    state->board[7][1] = state->board[7][6] = (Piece){ KNIGHT, BLACK };

    // Place bishops
    state->board[0][2] = state->board[0][5] = (Piece){ BISHOP, WHITE };
    state->board[7][2] = state->board[7][5] = (Piece){ BISHOP, BLACK };

    // Place queens
    state->board[0][3] = (Piece){ QUEEN, WHITE };
    state->board[7][3] = (Piece){ QUEEN, BLACK };

    // Place kings
    state->board[0][4] = (Piece){ KING, WHITE };
    state->board[7][4] = (Piece){ KING, BLACK };

    state->currentPlayer = WHITE;
}

void printBoard(const GameState *state) {
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece piece = state->board[row][col];
            if (piece.type == EMPTY) {
                printf(". ");
            } else {
                char symbol = ' ';
                switch (piece.type) {
                    case PAWN:   symbol = 'P'; break;
                    case ROOK:   symbol = 'R'; break;
                    case KNIGHT: symbol = 'N'; break;
                    case BISHOP: symbol = 'B'; break;
                    case QUEEN:  symbol = 'Q'; break;
                    case KING:   symbol = 'K'; break;
                    default: break;
                }
                if (piece.color == BLACK) symbol = tolower(symbol);
                printf("%c ", symbol);
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool isMoveValid(const GameState *state, int fromRow, int fromCol, int toRow, int toCol) {
    // Check if from the same color
    if (state->board[fromRow][fromCol].color != state->currentPlayer || 
        state->board[toRow][toCol].color == state->currentPlayer) {
        return false;
    }
    
    // Simplified movement logic just for demonstration  
    // Example: all pieces move like kings (one square in any direction)
    int rowDiff = abs(toRow - fromRow);
    int colDiff = abs(toCol - fromCol);
    if ((rowDiff <= 1 && colDiff <= 1)) {
        return true;
    }
    return false;
}

void makeMove(GameState *state, int fromRow, int fromCol, int toRow, int toCol) {
    state->board[toRow][toCol] = state->board[fromRow][fromCol];
    state->board[fromRow][fromCol] = (Piece){ EMPTY, WHITE }; // Empty piece
    state->currentPlayer = (state->currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
}

int main() {
    GameState state;
    initBoard(&state);

    while (true) {
        printBoard(&state);
        printf("Enter your move (e.g., e2 e4): ");
        
        char from[3], to[3];
        if (scanf("%2s %2s", from, to) != 2) {
            printf("Invalid input. Please try again.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        // Convert move from algebraic notation to board indices
        int fromRow = from[1] - '1', fromCol = from[0] - 'a';
        int toRow = to[1] - '1', toCol = to[0] - 'a';

        if (isMoveValid(&state, fromRow, fromCol, toRow, toCol)) {
            makeMove(&state, fromRow, fromCol, toRow, toCol);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}