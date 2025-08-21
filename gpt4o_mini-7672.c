//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define BOARD_SIZE 8
#define MAX_MOVE_LENGTH 5

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for Player1, 1 for Player2 (Cyberpunks)
} ChessGame;

void initializeBoard(ChessGame* game) {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };
    memcpy(game->board, initial, sizeof(initial));
    game->turn = 0; // Player1 starts 
}

void printBoard(ChessGame* game) {
    printf("\n--- Cyberpunk Chess Board ---\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\nTurn: %s\n", game->turn == 0 ? "Cyberpunk Player1" : "Cyberpunk Player2");
}

int isValidMove(char piece, int fromRow, int fromCol, int toRow, int toCol) {
    // Simplified validation just for movement; real chess logic would be complex.
    if (piece == ' ') return 0;
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0; // Move out of bounds
    }
    return 1; // Assume valid for simplistic purposes.
}

int movePiece(ChessGame* game, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = game->board[fromRow][fromCol];
    if (!isValidMove(piece, fromRow, fromCol, toRow, toCol)) {
        printf("Invalid move for piece at [%d][%d] to [%d][%d].\n", fromRow, fromCol, toRow, toCol);
        return 0;
    }
    game->board[toRow][toCol] = piece;
    game->board[fromRow][fromCol] = ' ';
    game->turn = 1 - game->turn; // Switch turn
    return 1;
}

void generateMove(char* move) {
    int fromRow = rand() % BOARD_SIZE;
    int fromCol = rand() % BOARD_SIZE;
    int toRow = rand() % BOARD_SIZE;
    int toCol = rand() % BOARD_SIZE;
    sprintf(move, "%c%d-%c%d", 'a' + fromCol, 8 - fromRow, 'a' + toCol, 8 - toRow);
}

void playGame() {
    ChessGame game;
    initializeBoard(&game);
    char move[MAX_MOVE_LENGTH];

    while (1) {
        printBoard(&game);
        if (game.turn == 0) {
            printf("Cyberpunk Player1's turn\n");
            printf("Enter your move (e.g., e2-e4): ");
            fgets(move, MAX_MOVE_LENGTH, stdin);
            int fromRow = 8 - (move[1] - '0');
            int fromCol = move[0] - 'a';
            int toRow = 8 - (move[4] - '0');
            int toCol = move[3] - 'a';
            if (!movePiece(&game, fromRow, fromCol, toRow, toCol)) {
                printf("Retry your move!\n");
            }
        } else {
            printf("Cyberpunk Player2's turn. Generating move...\n");
            generateMove(move);
            printf("Computer generated move: %s\n", move);
            int fromRow = 8 - (move[1] - '0');
            int fromCol = move[0] - 'a';
            int toRow = 8 - (move[4] - '0');
            int toCol = move[3] - 'a';
            movePiece(&game, fromRow, fromCol, toRow, toCol);
            sleep(2); // Wait a moment to simulate thought
        }
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}