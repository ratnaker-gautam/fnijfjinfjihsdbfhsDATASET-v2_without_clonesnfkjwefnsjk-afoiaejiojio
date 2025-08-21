//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 6
#define NUM_PLAYERS 2
#define WINNING_SCORE 50

typedef struct {
    char name[50];
    int score;
} Player;

void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]);
void rollDice(Player *player);
bool checkWinningCondition(Player *player);
void switchPlayer(Player *currentPlayer);
void playGame(Player players[NUM_PLAYERS]);

int main() {
    Player players[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, 50, stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove trailing newline
        players[i].score = 0;
    }

    playGame(players);

    return 0;
}

void playGame(Player players[NUM_PLAYERS]) {
    int board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    Player *currentPlayer = &players[0];

    while (true) {
        printf("\nCurrent Turn: %s\n", currentPlayer->name);
        printBoard(board);
        rollDice(currentPlayer);

        if (checkWinningCondition(currentPlayer)) {
            printf("Congratulations %s! You have won the game with a score of %d!\n",
                   currentPlayer->name, currentPlayer->score);
            break;
        }

        switchPlayer(currentPlayer);
    }
}

void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0; // Initialize all cells to 0
        }
    }
}

void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

void rollDice(Player *player) {
    int roll = rand() % 6 + 1; // Dice roll between 1 and 6
    printf("%s rolled a %d\n", player->name, roll);
    player->score += roll;

    // Increment board position
    int currentRow = player->score / BOARD_SIZE;
    int currentCol = player->score % BOARD_SIZE;
    if (currentRow < BOARD_SIZE) {
        printf("%s moved to position (%d, %d)\n", player->name, currentRow, currentCol);
    }
}

bool checkWinningCondition(Player *player) {
    return player->score >= WINNING_SCORE;
}

void switchPlayer(Player *currentPlayer) {
    if (currentPlayer->score % 2 == 0) {
        printf("%s's turn ended. Now it's time for the next player.\n", currentPlayer->name);
    } else {
        // Check against total players
        printf("Switching to next player...\n");
        if (currentPlayer->score > 0) {
            currentPlayer++;
            if (currentPlayer >= &currentPlayer[NUM_PLAYERS]) {
                currentPlayer = &currentPlayer[0];
            }
        }
    }
}