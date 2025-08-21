//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number range for bingo numbers
#define MAX_NUMBER_RANGE 75

// Bingo card data structure
typedef struct {
    int numbers[CARD_WIDTH][CARD_HEIGHT];
    int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Player data structure
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to initialize a bingo card
void init_card(BingoCard *card) {
    // Generate random numbers for the card
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->numbers[i][j] = rand() % MAX_NUMBER_RANGE + 1;
        }
    }

    // Initialize the marked array to 0
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->marked[i][j] = 0;
        }
    }
}

// Function to print a bingo card
void print_card(BingoCard card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf("%2d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
int check_win(BingoCard card) {
    // Check rows
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            count += card.marked[i][j];
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            count += card.marked[j][i];
        }
        if (count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        count1 += card.marked[i][i];
        count2 += card.marked[i][CARD_WIDTH - 1 - i];
    }
    if (count1 == CARD_WIDTH || count2 == CARD_WIDTH) {
        return 1;
    }

    return 0;
}

// Function to mark a number on a player's card
void mark_number(Player *player, int number) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (player->card.numbers[i][j] == number) {
                player->card.marked[i][j] = 1;
            }
        }
    }
}

// Function to play a round of bingo
int play_round(Player *players, int num_players, int number) {
    // Mark the number on each player's card
    for (int i = 0; i < num_players; i++) {
        mark_number(&players[i], number);
    }

    // Check if any player has won
    for (int i = 0; i < num_players; i++) {
        if (check_win(players[i].card)) {
            return i;
        }
    }

    return -1;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];

    // Initialize the players' cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        init_card(&players[i].card);
    }

    // Print the players' cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's card:\n", i + 1);
        print_card(players[i].card);
        printf("\n");
    }

    // Play the game
    int number;
    int winner;
    while ((winner = play_round(players, NUM_PLAYERS, number = rand() % MAX_NUMBER_RANGE + 1)) == -1) {
        printf("Number drawn: %d\n", number);
    }

    // Print the winning player's card
    printf("Player %d wins!\n", winner + 1);
    print_card(players[winner].card);

    return 0;
}