//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

enum Pieces { EMPTY, STARFIGHTER, CRUISER, DESTROYER, BATTLESHIP, SPACECRAFT, ENEMY_CRUISER, ENEMY_BATTLESHIP };
enum Players { PLAYER_ONE, PLAYER_TWO };

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
} ChessGame;

void initializeBoard(ChessGame *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    
    // Initialize Player One's Pieces
    game->board[0][0] = STARFIGHTER; game->board[0][1] = CRUISER; game->board[0][2] = DESTROYER; game->board[0][3] = BATTLESHIP;
    game->board[1][0] = SPACECRAFT; game->board[1][1] = SPACECRAFT; game->board[1][2] = SPACECRAFT; game->board[1][3] = SPACECRAFT;

    // Initialize Player Two's Pieces
    game->board[7][0] = ENEMY_CRUISER; game->board[7][1] = ENEMY_BATTLESHIP; game->board[7][2] = ENEMY_BATTLESHIP; game->board[7][3] = ENEMY_CRUISER;
    game->board[6][0] = ENEMY_CRUISER; game->board[6][1] = ENEMY_CRUISER; game->board[6][2] = ENEMY_CRUISER; game->board[6][3] = ENEMY_CRUISER;

    game->currentPlayer = PLAYER_ONE;
}

void printBoard(ChessGame *game) {
    const char *pieces[8] = {" ", "F", "C", "D", "B", "S", ".", "C", "B"};
    
    printf("Current Board:\n");
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s ", pieces[game->board[i][j]]);
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(ChessGame *game, int fromX, int fromY, int toX, int toY) {
    // Simple validation: check boundaries and if the destination is empty or an enemy piece
    if (fromX < 0 || fromX >= BOARD_SIZE || fromY < 0 || fromY >= BOARD_SIZE ||
        toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return 0;
    }
    return game->board[toX][toY] == EMPTY || (game->currentPlayer == PLAYER_ONE && game->board[toX][toY] >= ENEMY_CRUISER);
}

void playerMove(ChessGame *game) {
    int fromX, fromY, toX, toY;

    while (1) {
        printf("Player One Move (format: fromX fromY toX toY): ");
        scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);

        if (isMoveValid(game, fromX, fromY, toX, toY) && game->board[fromX][fromY] != EMPTY) {
            game->board[toX][toY] = game->board[fromX][fromY];
            game->board[fromX][fromY] = EMPTY;
            game->currentPlayer = PLAYER_TWO;
            break;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

void aiMove(ChessGame *game) {
    // Simple AI that randomly moves one of its pieces
    int fromX, fromY, toX, toY;

    srand(time(NULL));
    while (1) {
        fromX = rand() % BOARD_SIZE;
        fromY = rand() % BOARD_SIZE;

        if (game->board[fromX][fromY] >= ENEMY_CRUISER) {
            toX = rand() % BOARD_SIZE;
            toY = rand() % BOARD_SIZE;

            if (isMoveValid(game, fromX, fromY, toX, toY)) {
                game->board[toX][toY] = game->board[fromX][fromY];
                game->board[fromX][fromY] = EMPTY;
                game->currentPlayer = PLAYER_ONE;
                printf("AI Move: (%d, %d) to (%d, %d)\n", fromX, fromY, toX, toY);
                break;
            }
        }
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);

    while (1) {
        printBoard(&game);
        if (game.currentPlayer == PLAYER_ONE) {
            playerMove(&game);
        } else {
            aiMove(&game);
        }
    }

    return 0;
}