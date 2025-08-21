//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    int turn;
} ChessGame;

void initializeGame(ChessGame* game) {
    // Initialize pieces
    for (int i = 0; i < SIZE; i++) {
        game->board[1][i] = PAWN; // White pawns
        game->board[6][i] = PAWN; // Black pawns
    }
    game->board[0][0] = game->board[0][7] = ROOK;
    game->board[0][1] = game->board[0][6] = KNIGHT;
    game->board[0][2] = game->board[0][5] = BISHOP;
    game->board[0][3] = QUEEN;
    game->board[0][4] = KING;
    
    game->board[7][0] = game->board[7][7] = ROOK;
    game->board[7][1] = game->board[7][6] = KNIGHT;
    game->board[7][2] = game->board[7][5] = BISHOP;
    game->board[7][3] = QUEEN;
    game->board[7][4] = KING;

    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    game->turn = 0; // White starts
}

void printBoard(const ChessGame* game) {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            char pieceChar;
            switch (game->board[i][j]) {
                case PAWN: pieceChar = 'P'; break;
                case KNIGHT: pieceChar = 'N'; break;
                case BISHOP: pieceChar = 'B'; break;
                case ROOK: pieceChar = 'R'; break;
                case QUEEN: pieceChar = 'Q'; break;
                case KING: pieceChar = 'K'; break;
                default: pieceChar = '.'; break;
            }
            printf("%c ", pieceChar);
        }
        printf("\n");
    }
    printf("Turn: %s\n", game->turn % 2 == 0 ? "White" : "Black");
}

bool isMoveLegal(const ChessGame* game, int fromX, int fromY, int toX, int toY) {
    // Simple legality check: within bounds and target must be empty or opponent's piece
    if (toX < 0 || toX >= SIZE || toY < 0 || toY >= SIZE) return false;
    if (game->board[toX][toY] != EMPTY && (game->turn % 2 == 0 && game->board[toX][toY] < PAWN) || 
        (game->turn % 2 != 0 && game->board[toX][toY] > PAWN)) {
        return false;
    }
    return true; // This is overly simplistic; only checks for bounds and basic rules
}

void makeRandomMove(ChessGame* game) {
    int fromX, fromY, toX, toY;
    do {
        fromX = rand() % SIZE;
        fromY = rand() % SIZE;
        toX = rand() % SIZE;
        toY = rand() % SIZE;
    } while (game->board[fromX][fromY] == EMPTY || !isMoveLegal(game, fromX, fromY, toX, toY));
    
    game->board[toX][toY] = game->board[fromX][fromY];
    game->board[fromX][fromY] = EMPTY;
}

int main() {
    srand(time(NULL));
    
    ChessGame game;
    initializeGame(&game);
    printBoard(&game);
    
    while (true) {
        printf("It's your turn, Press enter to let the AI make a move...");
        getchar(); // Await user input

        makeRandomMove(&game);
        printBoard(&game);
        game.turn++;
    }
    
    return 0;
}