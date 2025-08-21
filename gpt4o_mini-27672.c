//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 5
#define MAX_GAMES 100

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position treasure;
    int gameBoard[SIZE][SIZE];
    int currentPlayer;
    int players[MAX_GAMES];
    int playerCount;
} Game;

void initializeGame(Game *game) {
    game->treasure.row = rand() % SIZE;
    game->treasure.col = rand() % SIZE;

    // Initialize game board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->gameBoard[i][j] = 0; // 0 means no challenge
        }
    }
    
    // Randomly place challenges on the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 4 == 0) { // 25% chance to place a challenge
                game->gameBoard[i][j] = (rand() % 3) + 1; // Challenges 1, 2, or 3
            }
        }
    }

    game->playerCount = 0;
    game->currentPlayer = -1;
}

void addPlayer(Game *game, int playerId) {
    if (game->playerCount < MAX_GAMES) {
        game->players[game->playerCount++] = playerId;
    } else {
        printf("Cannot add more players!\n");
    }
}

void printBoard(Game game) {
    printf("\nCurrent Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game.treasure.row == i && game.treasure.col == j) {
                printf("[T] "); // T for Treasure
            } else if (game.gameBoard[i][j] > 0) {
                printf("[%d] ", game.gameBoard[i][j]); // Challenges
            } else {
                printf("[ ] "); // Empty space
            }
        }
        printf("\n");
    }
}

void movePlayer(Game *game, int playerId, Position move) {
    Position newPos = {game->players[playerId * 2 + 0] + move.row, 
                       game->players[playerId * 2 + 1] + move.col};
    
    // Check boundaries
    if (newPos.row < 0 || newPos.row >= SIZE || newPos.col < 0 || newPos.col >= SIZE) {
        printf("Move out of bounds! Try again.\n");
        return;
    }

    // Update player position
    game->players[playerId * 2 + 0] = newPos.row;
    game->players[playerId * 2 + 1] = newPos.col;

    printf("Player %d moves to (%d, %d)\n", playerId + 1, newPos.row, newPos.col);
    
    // Check for challenges or treasure
    if (game->gameBoard[newPos.row][newPos.col] > 0) {
        printf("Oh no! You faced a challenge: %d! You need to solve it!\n", 
               game->gameBoard[newPos.row][newPos.col]);
    }

    if (newPos.row == game->treasure.row && newPos.col == game->treasure.col) {
        printf("Congratulations Player %d! You found the treasure!\n", playerId + 1);
        exit(0); // End game
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    Game game;
    initializeGame(&game);
    
    int playerCount;
    printf("Enter number of players: ");
    scanf("%d", &playerCount);
    
    for (int i = 0; i < playerCount; i++) {
        addPlayer(&game, i);
        game.players[i * 2 + 0] = rand() % SIZE; // Random starting position
        game.players[i * 2 + 1] = rand() % SIZE; // Random starting position
    }

    while (1) {
        for (int i = 0; i < playerCount; i++) {
            game.currentPlayer = i;
            printBoard(game);

            printf("Player %d, enter your move (row col) (Example: 1 1): ", i + 1);
            Position move;
            scanf("%d %d", &move.row, &move.col);

            movePlayer(&game, i, move);
        }
    }

    return 0;
}