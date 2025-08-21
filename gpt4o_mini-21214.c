//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for White, 1 for Black
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    game->board[0][0] = game->board[0][7] = WHITE; // White Rooks
    game->board[0][1] = game->board[0][6] = WHITE; // White Knights
    game->board[0][2] = game->board[0][5] = WHITE; // White Bishops
    game->board[0][3] = WHITE; // White Queen
    game->board[0][4] = WHITE; // White King
    for (int j = 0; j < BOARD_SIZE; j++) {
        game->board[1][j] = WHITE; // White Pawns
        game->board[6][j] = BLACK; // Black Pawns
    }
    game->board[7][0] = game->board[7][7] = BLACK; // Black Rooks
    game->board[7][1] = game->board[7][6] = BLACK; // Black Knights
    game->board[7][2] = game->board[7][5] = BLACK; // Black Bishops
    game->board[7][3] = BLACK; // Black Queen
    game->board[7][4] = BLACK; // Black King
    game->turn = 0; // White starts first
}

void printBoard(const GameState *game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------\n");
}

int isValidMove(int startX, int startY, int endX, int endY, const GameState *game) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (game->board[endX][endY] != EMPTY && (game->board[endX][endY] == game->board[startX][startY])) return 0;
    return 1; // Allow simple moves for now
}

void aiMove(GameState *game) {
    srand(time(NULL));
    int startX, startY, endX, endY;
    do {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        endX = rand() % BOARD_SIZE;
        endY = rand() % BOARD_SIZE;
    } while (!isValidMove(startX, startY, endX, endY, game) || game->board[startX][startY] == EMPTY);
    
    // Perform the move
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;
}

void playerMove(GameState *game) {
    char move[5];
    int startX, startY, endX, endY;

    printf("Enter your move (e.g., e2 e4): ");
    fgets(move, sizeof(move), stdin);
    startY = move[0] - 'a';
    startX = BOARD_SIZE - (move[1] - '0');
    endY = move[3] - 'a';
    endX = BOARD_SIZE - (move[4] - '0');

    if (isValidMove(startX, startY, endX, endY, game)) {
        game->board[endX][endY] = game->board[startX][startY];
        game->board[startX][startY] = EMPTY;
    } else {
        printf("Invalid move. Try again.\n");
        playerMove(game); // Recursive call until a valid move is made
    }
}

int main() {
    GameState game;
    initializeBoard(&game);
    while (1) {
        printBoard(&game);
        if (game.turn == 0) {
            playerMove(&game);
            game.turn = 1; // Switch turn to black
        } else {
            aiMove(&game);
            game.turn = 0; // Switch turn to white
        }
    }
    return 0;
}