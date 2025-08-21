//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'O'
#define PLAYER2 'X'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int playerTurn;
} GameState;

void initializeBoard(GameState *game) {
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            if((i + j) % 2 == 1) {
                if(i < 3)
                    game->board[i][j] = PLAYER1;
                else if(i > 4)
                    game->board[i][j] = PLAYER2;
                else
                    game->board[i][j] = EMPTY;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(const GameState *game) {
    printf("  A B C D E F G H\n");
    for(int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for(int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    char currentPlayer = game->playerTurn == 1 ? PLAYER1 : PLAYER2;
    char opponent = game->playerTurn == 1 ? PLAYER2 : PLAYER1;

    if(toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE)
        return 0;

    if(game->board[toRow][toCol] != EMPTY)
        return 0;

    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;

    // Check normal move
    if (abs(rowDiff) == 1 && abs(colDiff) == 1 && game->board[fromRow][fromCol] == currentPlayer)
        return 1;

    // Check for jump
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int jumpedRow = (fromRow + toRow) / 2;
        int jumpedCol = (fromCol + toCol) / 2;
        if(game->board[jumpedRow][jumpedCol] == opponent)
            return 1;
    }
    
    return 0;
}

void makeMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    char currentPlayer = game->playerTurn == 1 ? PLAYER1 : PLAYER2;
    game->board[toRow][toCol] = currentPlayer;
    game->board[fromRow][fromCol] = EMPTY;

    // Check for jump and remove opponent piece
    if (abs(toRow - fromRow) == 2) {
        int jumpedRow = (fromRow + toRow) / 2;
        int jumpedCol = (fromCol + toCol) / 2;
        game->board[jumpedRow][jumpedCol] = EMPTY;
    }
}

int checkWin(const GameState *game) {
    int player1Count = 0;
    int player2Count = 0;
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            if(game->board[i][j] == PLAYER1) player1Count++;
            if(game->board[i][j] == PLAYER2) player2Count++;
        }
    }
    if(player1Count == 0)
        return 2; // Player 2 wins
    if(player2Count == 0)
        return 1; // Player 1 wins
    return 0; // No winner yet
}

void playGame() {
    GameState game;
    initializeBoard(&game);
    game.playerTurn = 1;

    while(1) {
        printBoard(&game);
        int fromRow, fromCol, toRow, toCol;
        printf("Player %d's turn (Format: fromRow fromCol toRow toCol): ", game.playerTurn);
        char colFrom, colTo;
        scanf(" %c %d %c %d", &colFrom, &fromRow, &colTo, &toRow);
        fromCol = colFrom - 'A';
        toCol = colTo - 'A';
        fromRow -= 1;
        toRow -= 1;

        if(isMoveValid(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            game.playerTurn = (game.playerTurn == 1) ? 2 : 1;
        } else {
            printf("Invalid move. Please try again.\n");
        }

        int result = checkWin(&game);
        if(result != 0) {
            printBoard(&game);
            printf("Player %d wins!\n", result);
            break;
        }
    }
}

int main() {
    playGame();
    return 0;
}