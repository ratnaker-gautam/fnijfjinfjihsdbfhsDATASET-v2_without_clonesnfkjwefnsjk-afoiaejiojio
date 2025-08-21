//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

// Define the pieces
typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

// Structure representing a square on the chessboard
typedef struct {
    Piece piece;
    Color color;
} Square;

// The Chess Board
typedef struct {
    Square board[SIZE][SIZE];
} ChessBoard;

// Function Prototypes
void initializeBoard(ChessBoard *chessboard);
void printBoard(const ChessBoard *chessboard);
bool isMoveValid(ChessBoard *chessboard, int startX, int startY, int endX, int endY);
void makeMove(ChessBoard *chessboard, int startX, int startY, int endX, int endY);
bool hasValidMoves(ChessBoard *chessboard, Color color);
bool isCheck(ChessBoard *chessboard, Color color);
void aiMove(ChessBoard *chessboard, Color color);

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    
    Color currentPlayer = WHITE;
    int startX, startY, endX, endY;

    printf("Welcome to the thrilling Chess AI!\n\n");

    while (true) {
        // Print the board
        printBoard(&chessboard);
        
        // Check for validity of moves
        if (!hasValidMoves(&chessboard, currentPlayer)) {
            printf("%s has no valid moves!\n", currentPlayer == WHITE ? "White" : "Black");
            break;
        }

        if (currentPlayer == WHITE) {
            // Player move
            printf("White's turn! Enter your move (startX startY endX endY): ");
            scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
            if (isMoveValid(&chessboard, startX, startY, endX, endY)) {
                makeMove(&chessboard, startX, startY, endX, endY);
                currentPlayer = BLACK;
            } else {
                printf("Invalid move! Try again.\n");
            }
        } else {
            // AI Move
            printf("AI's turn!\n");
            aiMove(&chessboard, BLACK);
            currentPlayer = WHITE;
        }
    }

    printf("Game Over!\n");
    return 0;
}

void initializeBoard(ChessBoard *chessboard) {
    memset(chessboard->board, 0, sizeof(chessboard->board));
    // Set up pieces for white
    chessboard->board[0][0] = (Square){ROOK, WHITE};
    chessboard->board[0][1] = (Square){KNIGHT, WHITE};
    chessboard->board[0][2] = (Square){BISHOP, WHITE};
    chessboard->board[0][3] = (Square){QUEEN, WHITE};
    chessboard->board[0][4] = (Square){KING, WHITE};
    chessboard->board[0][5] = (Square){BISHOP, WHITE};
    chessboard->board[0][6] = (Square){KNIGHT, WHITE};
    chessboard->board[0][7] = (Square){ROOK, WHITE};
    for (int i = 0; i < SIZE; i++) {
        chessboard->board[1][i] = (Square){PAWN, WHITE};
    }

    // Set up pieces for black
    chessboard->board[7][0] = (Square){ROOK, BLACK};
    chessboard->board[7][1] = (Square){KNIGHT, BLACK};
    chessboard->board[7][2] = (Square){BISHOP, BLACK};
    chessboard->board[7][3] = (Square){QUEEN, BLACK};
    chessboard->board[7][4] = (Square){KING, BLACK};
    chessboard->board[7][5] = (Square){BISHOP, BLACK};
    chessboard->board[7][6] = (Square){KNIGHT, BLACK};
    chessboard->board[7][7] = (Square){ROOK, BLACK};
    for (int i = 0; i < SIZE; i++) {
        chessboard->board[6][i] = (Square){PAWN, BLACK};
    }
}

void printBoard(const ChessBoard *chessboard) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            Square sq = chessboard->board[i][j];
            if (sq.piece == EMPTY) {
                printf(". ");
            } else {
                char symbols[] = {'P', 'R', 'N', 'B', 'Q', 'K'};
                char symbol = sq.color == WHITE ? symbols[sq.piece - 1] : symbols[sq.piece - 1] + 'a' - 'A';
                printf("%c ", symbol);
            }
        }
        printf("\n");
    }
}

bool isMoveValid(ChessBoard *chessboard, int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return false;
    }

    Square startSquare = chessboard->board[startX][startY];
    Square endSquare = chessboard->board[endX][endY];

    // Validate if starting square has a piece
    if (startSquare.piece == EMPTY || (endSquare.color == startSquare.color)) {
        return false;
    }

    // Simple movement rules (does not account for actual chess rules)
    if (startSquare.piece == PAWN) {
        if (startSquare.color == WHITE) {
            return endX == startX + 1 && endY == startY;
        } else {
            return endX == startX - 1 && endY == startY;
        }
    }
    return true; // Allow other pieces just for simplification
}

void makeMove(ChessBoard *chessboard, int startX, int startY, int endX, int endY) {
    chessboard->board[endX][endY] = chessboard->board[startX][startY];
    chessboard->board[startX][startY] = (Square){EMPTY, WHITE};
}

bool hasValidMoves(ChessBoard *chessboard, Color color) {
    // Scan for any valid moves
    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (chessboard->board[x][y].color == color) {
                for (int x2 = 0; x2 < SIZE; x2++) {
                    for (int y2 = 0; y2 < SIZE; y2++) {
                        if (isMoveValid(chessboard, x, y, x2, y2)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void aiMove(ChessBoard *chessboard, Color color) {
    printf("AI is thinking...\n");
    // Simple AI logic for demonstration (random move logic)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (chessboard->board[i][j].color == color) {
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isMoveValid(chessboard, i, j, x, y)) {
                            makeMove(chessboard, i, j, x, y);
                            printf("AI moved piece from (%d, %d) to (%d, %d)\n", i, j, x, y);
                            return;
                        }
                    }
                }
            }
        }
    }
    printf("AI found no moves!\n");
}