//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card size
#define CARD_SIZE 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number of numbers to draw
#define MAX_NUMBERS 75

// Bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Player
typedef struct {
    BingoCard card;
    int won;
} Player;

// Function to initialize a bingo card
void initializeCard(BingoCard *card) {
    // Set all numbers to 0
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }

    // Generate random numbers
    srand(time(NULL));
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number = rand() % MAX_NUMBERS + 1;
            while (card->numbers[i][j] == 0) {
                if (number != 0) {
                    card->numbers[i][j] = number;
                } else {
                    number = rand() % MAX_NUMBERS + 1;
                }
            }
        }
    }
}

// Function to print a bingo card
void printCard(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to mark a number on a bingo card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a bingo card has won
int checkBingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[j][i] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i] == 1) {
            count1++;
        }
        if (card->marked[i][CARD_SIZE - i - 1] == 1) {
            count2++;
        }
    }
    if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
        return 1;
    }

    return 0;
}

// Main function
int main() {
    // Initialize players
    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        initializeCard(&players[i].card);
        players[i].won = 0;
    }

    // Draw numbers
    int numbers[MAX_NUMBERS];
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = 0;
    }
    int numDrawn = 0;
    while (numDrawn < MAX_NUMBERS) {
        int number = rand() % MAX_NUMBERS + 1;
        if (numbers[number] == 0) {
            numbers[number] = 1;
            numDrawn++;
            printf("Number drawn: %d\n", number);

            // Mark numbers on player cards
            for (int i = 0; i < NUM_PLAYERS; i++) {
                markNumber(&players[i].card, number);
            }

            // Check for winners
            for (int i = 0; i < NUM_PLAYERS; i++) {
                if (checkBingo(&players[i].card) && !players[i].won) {
                    printf("Player %d wins!\n", i + 1);
                    players[i].won = 1;
                }
            }

            if (numDrawn == MAX_NUMBERS) {
                printf("No more winners!\n");
            }
        }
    }

    return 0;
}