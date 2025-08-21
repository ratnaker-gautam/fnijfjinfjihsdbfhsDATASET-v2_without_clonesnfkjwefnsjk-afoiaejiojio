//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Enum to represent piece types and colors
typedef enum { NONE, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player color;    
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Player turn;
} ChessGame;

// Function to initialize the chess board
void initializeBoard(ChessGame *game) {
    // Set up pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].type = PAWN;
        game->board[1][i].color = WHITE;
        game->board[6][i].type = PAWN;
        game->board[6][i].color = BLACK;
    }

    // Set up rooks
    game->board[0][0] = game->board[0][7] = (Piece){ROOK, WHITE};
    game->board[7][0] = game->board[7][7] = (Piece){ROOK, BLACK};

    // Set up knights
    game->board[0][1] = game->board[0][6] = (Piece){KNIGHT, WHITE};
    game->board[7][1] = game->board[7][6] = (Piece){KNIGHT, BLACK};

    // Set up bishops
    game->board[0][2] = game->board[0][5] = (Piece){BISHOP, WHITE};
    game->board[7][2] = game->board[7][5] = (Piece){BISHOP, BLACK};

    // Set up queens and kings
    game->board[0][3] = (Piece){QUEEN, WHITE};
    game->board[0][4] = (Piece){KING, WHITE};
    game->board[7][3] = (Piece){QUEEN, BLACK};
    game->board[7][4] = (Piece){KING, BLACK};

    // Initialize remaining squares to NONE
    for (int i = 2; i < 6; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            game->board[i][j] = (Piece){NONE, WHITE};

    game->turn = WHITE;
}

// Function to print the chess board
void printBoard(const ChessGame *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = game->board[i][j];
            char symbol = '.';
            if (piece.type == PAWN) symbol = (piece.color == WHITE) ? 'P' : 'p';
            else if (piece.type == KNIGHT) symbol = (piece.color == WHITE) ? 'N' : 'n';
            else if (piece.type == BISHOP) symbol = (piece.color == WHITE) ? 'B' : 'b';
            else if (piece.type == ROOK) symbol = (piece.color == WHITE) ? 'R' : 'r';
            else if (piece.type == QUEEN) symbol = (piece.color == WHITE) ? 'Q' : 'q';
            else if (piece.type == KING) symbol = (piece.color == WHITE) ? 'K' : 'k';

            printf("%c ", symbol);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

// Function to switch turns
void switchTurn(ChessGame *game) {
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

// Main game loop
void playGame() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);
    
    while (true) {
        char input[5];
        printf("%s's turn (enter move in format e2 to e4): ", (game.turn == WHITE) ? "White" : "Black");
        fgets(input, sizeof(input), stdin);

        // Basic input validation
        if (strcmp(input, "exit\n") == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        // Here we would process the movement of pieces (not implemented)
        // This is a placeholder as it requires more code for movement validation
        printf("You entered: %s", input);
        // MovePiece(input, &game); // Implement this function to move pieces

        printBoard(&game);
        switchTurn(&game);
    }
}

int main() {
    playGame();
    return 0;
}