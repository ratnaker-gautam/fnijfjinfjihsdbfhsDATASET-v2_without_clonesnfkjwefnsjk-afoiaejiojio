//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentTurn;
} ChessGame;

void initializeBoard(ChessGame* game) {
    // Initialize empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    // Place pieces
    game->board[0][0] = game->board[0][7] = BLACK; // Rooks
    game->board[0][1] = game->board[0][6] = BLACK; // Knights
    game->board[0][2] = game->board[0][5] = BLACK; // Bishops
    game->board[0][3] = BLACK; // Queen
    game->board[0][4] = BLACK; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        game->board[1][j] = BLACK; // Pawns
    }
    
    game->board[7][0] = game->board[7][7] = WHITE; // Rooks
    game->board[7][1] = game->board[7][6] = WHITE; // Knights
    game->board[7][2] = game->board[7][5] = WHITE; // Bishops
    game->board[7][3] = WHITE; // Queen
    game->board[7][4] = WHITE; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        game->board[6][j] = WHITE; // Pawns
    }

    game->currentTurn = WHITE; // White starts first
}

void printBoard(const ChessGame* game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("Current turn: %c\n", game->currentTurn);
}

bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const ChessGame* game) {
    // Basic validation: check range and not moving to own piece
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false;
    }
    if (game->board[toRow][toCol] != EMPTY && 
        game->board[toRow][toCol] == game->board[fromRow][fromCol]) {
        return false;
    }
    // Additional rules can be added for specific piece movements here
    return true;
}

void makeMove(ChessGame* game, int fromRow, int fromCol, int toRow, int toCol) {
    if (isValidMove(fromRow, fromCol, toRow, toCol, game)) {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = EMPTY;
        game->currentTurn = (game->currentTurn == WHITE) ? BLACK : WHITE; // Switch turns
    }
}

void parseMove(const char* move, int* fromRow, int* fromCol, int* toRow, int* toCol) {
    // Example move: "e2 e4"
    *fromCol = move[0] - 'a'; 
    *fromRow = 8 - (move[1] - '0'); 
    *toCol = move[3] - 'a';
    *toRow = 8 - (move[4] - '0');
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);

    char input[10];
    while (true) {
        printf("Enter your move (e.g., 'e2 e4') or 'quit' to exit: ");
        fgets(input, 10, stdin);
        
        if (strncmp(input, "quit", 4) == 0) {
            break;
        }

        int fromRow, fromCol, toRow, toCol;
        parseMove(input, &fromRow, &fromCol, &toRow, &toCol);
        makeMove(&game, fromRow, fromCol, toRow, toCol);
        printBoard(&game);
    }

    printf("Thanks for playing!\n");
    return 0;
}