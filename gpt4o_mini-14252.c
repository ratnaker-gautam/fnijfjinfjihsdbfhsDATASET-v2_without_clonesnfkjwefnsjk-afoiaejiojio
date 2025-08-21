//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    int color; // 0 for white, 1 for black
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int movePiece(char *move);
int isValidMove(int startRow, int startCol, int endRow, int endCol);
int parseMove(char *move, int *startRow, int *startCol, int *endRow, int *endCol);

int main() {
    char move[5];

    initializeBoard();

    while (1) {
        printBoard();
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);

        // Remove newline character from the input
        move[strcspn(move, "\n")] = 0;

        if (strcmp(move, "exit") == 0) {
            break;
        }

        if (movePiece(move) == 0) {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}

void initializeBoard() {
    // Initialize empty squares
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = EMPTY;
            board[i][j].color = -1; // No color
        }
    }
    
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = PAWN;
        board[1][i].color = 1; // Black
        board[6][i].type = PAWN;
        board[6][i].color = 0; // White
    }

    // Place rooks
    board[0][0].type = board[0][7].type = ROOK;
    board[0][0].color = board[0][7].color = 1; // Black
    board[7][0].type = board[7][7].type = ROOK;
    board[7][0].color = board[7][7].color = 0; // White

    // Place knights
    board[0][1].type = board[0][6].type = KNIGHT;
    board[0][1].color = board[0][6].color = 1; // Black
    board[7][1].type = board[7][6].type = KNIGHT;
    board[7][1].color = board[7][6].color = 0; // White

    // Place bishops
    board[0][2].type = board[0][5].type = BISHOP;
    board[0][2].color = board[0][5].color = 1; // Black
    board[7][2].type = board[7][5].type = BISHOP;
    board[7][2].color = board[7][5].color = 0; // White

    // Place queens and kings
    board[0][3].type = QUEEN;
    board[0][3].color = 1; // Black
    board[0][4].type = KING;
    board[0][4].color = 1; // Black

    board[7][3].type = QUEEN;
    board[7][3].color = 0; // White
    board[7][4].type = KING;
    board[7][4].color = 0; // White
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].type) {
                case PAWN:   printf("P "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case ROOK:   printf("R "); break;
                case QUEEN:  printf("Q "); break;
                case KING:   printf("K "); break;
                default:     printf(". "); break;
            }
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n\n");
}

int movePiece(char *move) {
    int startRow, startCol, endRow, endCol;
    if (!parseMove(move, &startRow, &startCol, &endRow, &endCol)) {
        return 0; // Invalid move format
    }

    if (!isValidMove(startRow, startCol, endRow, endCol)) {
        return 0; // Invalid move according to chess rules
    }

    // Perform the move
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol].type = EMPTY;
    return 1; // Move successful
}

int parseMove(char *move, int *startRow, int *startCol, int *endRow, int *endCol) {
    char start[3], end[3];
    if (sscanf(move, "%2s %2s", start, end) != 2) {
        return 0; // Invalid input
    }
    
    *startRow = 8 - (start[1] - '0');
    *startCol = start[0] - 'a';
    *endRow = 8 - (end[1] - '0');
    *endCol = end[0] - 'a';

    // Check bounds
    if (*startRow < 0 || *startRow >= BOARD_SIZE || *startCol < 0 || *startCol >= BOARD_SIZE ||
        *endRow < 0 || *endRow >= BOARD_SIZE || *endCol < 0 || *endCol >= BOARD_SIZE) {
        return 0;
    }
    
    return 1;
}

int isValidMove(int startRow, int startCol, int endRow, int endCol) {
    // Simple validation for a pawn move (to be expanded with rules for other pieces)
    Piece piece = board[startRow][startCol];

    if (piece.type == PAWN) {
        int direction = (piece.color == 0) ? -1 : 1; // White moves up, Black moves down
        if (endRow == startRow + direction && startCol == endCol && board[endRow][endCol].type == EMPTY) {
            return 1; // Simple pawn move
        }
    }
  
    return 0; // Default invalid move
}