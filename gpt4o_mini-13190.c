//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} GameState;

void initializeBoard(GameState *game) {
    memset(game, 0, sizeof(GameState));

    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].type = PAWN;
        game->board[1][i].color = WHITE;
        game->board[6][i].type = PAWN;
        game->board[6][i].color = BLACK;
    }

    // Rooks
    game->board[0][0].type = ROOK;
    game->board[0][7].type = ROOK;
    game->board[7][0].type = ROOK;
    game->board[7][7].type = ROOK;
    game->board[0][0].color = WHITE;
    game->board[0][7].color = WHITE;
    game->board[7][0].color = BLACK;
    game->board[7][7].color = BLACK;

    // Knights
    game->board[0][1].type = KNIGHT;
    game->board[0][6].type = KNIGHT;
    game->board[7][1].type = KNIGHT;
    game->board[7][6].type = KNIGHT;
    game->board[0][1].color = WHITE;
    game->board[0][6].color = WHITE;
    game->board[7][1].color = BLACK;
    game->board[7][6].color = BLACK;

    // Bishops
    game->board[0][2].type = BISHOP;
    game->board[0][5].type = BISHOP;
    game->board[7][2].type = BISHOP;
    game->board[7][5].type = BISHOP;
    game->board[0][2].color = WHITE;
    game->board[0][5].color = WHITE;
    game->board[7][2].color = BLACK;
    game->board[7][5].color = BLACK;

    // Queens
    game->board[0][3].type = QUEEN;
    game->board[7][3].type = QUEEN;
    game->board[0][3].color = WHITE;
    game->board[7][3].color = BLACK;

    // Kings
    game->board[0][4].type = KING;
    game->board[7][4].type = KING;
    game->board[0][4].color = WHITE;
    game->board[7][4].color = BLACK;
}

void printBoard(GameState *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = game->board[i][j];
            if (piece.type == EMPTY) {
                printf(". ");
            } else {
                char representation = ' ';
                switch (piece.type) {
                    case PAWN: representation = 'P'; break;
                    case KNIGHT: representation = 'N'; break;
                    case BISHOP: representation = 'B'; break;
                    case ROOK: representation = 'R'; break;
                    case QUEEN: representation = 'Q'; break;
                    case KING: representation = 'K'; break;
                    default: break;
                }
                // Use lowercase for black pieces
                if (piece.color == BLACK) {
                    representation = tolower(representation);
                }
                printf("%c ", representation);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(GameState *game, int startRow, int startCol, int endRow, int endCol, Player player) {
    // Placeholder for detailed move validation (could integrate rules for each piece)
    // Keep moves within bounds and check if the end position is not occupied by the same color
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;  // Out of bounds
    }
    Piece startPiece = game->board[startRow][startCol];
    Piece endPiece = game->board[endRow][endCol];
    return (startPiece.color == player) && (endPiece.color != player);
}

void makeMove(GameState *game, int startRow, int startCol, int endRow, int endCol) {
    Piece piece = game->board[startRow][startCol];
    game->board[endRow][endCol] = piece;
    game->board[startRow][startCol].type = EMPTY;
}

int main() {
    GameState game;
    initializeBoard(&game);

    int startRow, startCol, endRow, endCol;
    Player currentPlayer = WHITE;

    while (1) {
        printBoard(&game);
        printf("Player %s, enter your move (startRow startCol endRow endCol): ", currentPlayer == WHITE ? "WHITE" : "BLACK");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (isMoveValid(&game, startRow, startCol, endRow, endCol, currentPlayer)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }

    return 0;
}