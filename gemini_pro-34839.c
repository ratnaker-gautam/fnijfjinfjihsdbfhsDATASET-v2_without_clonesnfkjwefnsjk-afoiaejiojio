//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number of balls to draw
#define MAX_BALLS 75

// Bingo card struct
typedef struct {
    int numbers[CARD_WIDTH][CARD_HEIGHT];
    int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Player struct
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to initialize a bingo card
void initCard(BingoCard *card) {
    // Generate random numbers for the card
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->numbers[i][j] = rand() % MAX_BALLS + 1;
        }
    }

    // Initialize the marked array to all zeros
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->marked[i][j] = 0;
        }
    }
}

// Function to print a bingo card
void printCard(BingoCard *card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to mark a number on a bingo card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a bingo card has won
int checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < CARD_HEIGHT; j++) {
        int count = 0;
        for (int i = 0; i < CARD_WIDTH; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
        if (card->marked[i][CARD_WIDTH - 1 - i]) {
            count2++;
        }
    }
    if (count1 == CARD_WIDTH || count2 == CARD_WIDTH) {
        return 1;
    }

    // No winning pattern found
    return 0;
}

// Function to play a round of bingo
void playRound(Player *players, int numPlayers) {
    // Draw a random ball
    int ball = rand() % MAX_BALLS + 1;

    // Mark the ball on each player's card
    for (int i = 0; i < numPlayers; i++) {
        markNumber(&players[i].card, ball);
    }

    // Check if any players have won
    for (int i = 0; i < numPlayers; i++) {
        if (checkWin(&players[i].card)) {
            players[i].score++;
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];

    // Initialize the players' cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        initCard(&players[i].card);
    }

    // Play the game until a player reaches the winning score
    while (1) {
        playRound(players, NUM_PLAYERS);

        // Check if any players have reached the winning score
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (players[i].score >= 5) {
                printf("Player %d wins!\n", i + 1);
                return 0;
            }
        }
    }

    return 0;
}