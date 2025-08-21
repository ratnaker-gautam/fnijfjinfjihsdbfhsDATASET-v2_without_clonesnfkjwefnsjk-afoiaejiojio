//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLUMNS 5

// Define the maximum number that can be drawn
#define MAX_NUMBER 75

// Define the number of players
#define NUM_PLAYERS 4

// Define the data structure for a bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Define the data structure for a player
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to initialize the bingo card
void initialize_card(BingoCard *card) {
    // Set all numbers to 0
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }

    // Generate 25 random numbers between 1 and 75
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number;
            do {
                number = rand() % MAX_NUMBER + 1;
            } while (card->numbers[i][j] != 0 && number != card->numbers[i][j]);
            card->numbers[i][j] = number;
        }
    }
}

// Function to print the bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to mark a number on the bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a player has won
int check_win(BingoCard *card) {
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
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i] == 1) {
            count1++;
        }
    }
    if (count1 == CARD_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][CARD_SIZE - 1 - i] == 1) {
            count2++;
        }
    }
    if (count2 == CARD_SIZE) {
        return 1;
    }

    // No win
    return 0;
}

// Function to play the bingo game
void play_bingo(Player *players, int num_players) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the bingo cards
    for (int i = 0; i < num_players; i++) {
        initialize_card(&players[i].card);
    }

    // Draw numbers until a player wins
    int number;
    do {
        // Generate a random number
        number = rand() % MAX_NUMBER + 1;

        // Mark the number on each player's card
        for (int i = 0; i < num_players; i++) {
            mark_number(&players[i].card, number);
        }

        // Check if any player has won
        for (int i = 0; i < num_players; i++) {
            if (check_win(&players[i].card)) {
                // Player has won
                players[i].score++;
                printf("Player %d has won!\n", i + 1);
                return;
            }
        }
    } while (1);
}

// Main function
int main() {
    // Create the players
    Player players[NUM_PLAYERS];

    // Play the bingo game
    play_bingo(players, NUM_PLAYERS);

    // Print the final scores
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: %d\n", i + 1, players[i].score);
    }

    return 0;
}