//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

typedef struct {
    Piece type;
    bool is_white;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessboard->board[i][j].type = EMPTY;
            chessboard->board[i][j].is_white = false;
        }
    }

    // Setup pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[1][i] = (Square){PAWN, true}; // White
        chessboard->board[6][i] = (Square){PAWN, false}; // Black
    }

    // Setup rooks
    chessboard->board[0][0] = chessboard->board[0][7] = (Square){ROOK, true};
    chessboard->board[7][0] = chessboard->board[7][7] = (Square){ROOK, false};

    // Setup knights
    chessboard->board[0][1] = chessboard->board[0][6] = (Square){KNIGHT, true};
    chessboard->board[7][1] = chessboard->board[7][6] = (Square){KNIGHT, false};

    // Setup bishops
    chessboard->board[0][2] = chessboard->board[0][5] = (Square){BISHOP, true};
    chessboard->board[7][2] = chessboard->board[7][5] = (Square){BISHOP, false};

    // Setup kings and queens
    chessboard->board[0][3] = (Square){QUEEN, true};
    chessboard->board[0][4] = (Square){KING, true};
    chessboard->board[7][3] = (Square){QUEEN, false};
    chessboard->board[7][4] = (Square){KING, false};
}

void printBoard(ChessBoard *chessboard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece p = chessboard->board[i][j].type;
            if (p == EMPTY) {
                printf(". ");
            } else {
                char piece_char = "PNBRQK"[p - 1];
                printf("%c%c ", chessboard->board[i][j].is_white ? piece_char : piece_char + 32);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int materialValue(Piece piece) {
    switch (piece) {
        case PAWN: return 1;
        case KNIGHT: return 3;
        case BISHOP: return 3;
        case ROOK: return 5;
        case QUEEN: return 9;
        case KING: return 0;
        default: return 0;
    }
}

int evaluateBoard(ChessBoard *chessboard) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessboard->board[i][j].type != EMPTY) {
                if (chessboard->board[i][j].is_white) {
                    score += materialValue(chessboard->board[i][j].type);
                } else {
                    score -= materialValue(chessboard->board[i][j].type);
                }
            }
        }
    }
    return score;
}

bool isValidMove(ChessBoard *chessboard, int x1, int y1, int x2, int y2) {
    // Simplified for demo purposes: only allow moving to an empty square
    return (x2 >= 0 && x2 < BOARD_SIZE && y2 >= 0 && y2 < BOARD_SIZE &&
            (chessboard->board[x2][y2].type == EMPTY || 
             chessboard->board[x2][y2].is_white != chessboard->board[x1][y1].is_white));
}

void makeMove(ChessBoard *chessboard, int x1, int y1, int x2, int y2) {
    chessboard->board[x2][y2] = chessboard->board[x1][y1];
    chessboard->board[x1][y1] = (Square){EMPTY, false};
}

void aiMove(ChessBoard *chessboard) {
    // Simple AI: moves the first piece it can
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessboard->board[i][j].is_white == false && chessboard->board[i][j].type != EMPTY) {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(chessboard, i, j, x, y)) {
                            makeMove(chessboard, i, j, x, y);
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    printBoard(&chessboard);

    bool game_over = false;
    while (!game_over) {
        int x1, y1, x2, y2;

        // Player move
        printf("Enter your move (from x y to x y): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        
        if (isValidMove(&chessboard, x1, y1, x2, y2)) {
            makeMove(&chessboard, x1, y1, x2, y2);
        } else {
            printf("Invalid move. Try again.\n");
            continue;
        }

        printBoard(&chessboard);
        printf("Board evaluation: %d\n", evaluateBoard(&chessboard));

        // AI move
        aiMove(&chessboard);
        printBoard(&chessboard);
        printf("Board evaluation: %d\n", evaluateBoard(&chessboard));
    }

    printf("Game over.\n");
    return 0;
}