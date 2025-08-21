//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Define the range of numbers on the bingo card
#define MIN_NUMBER 1
#define MAX_NUMBER 75

// Define the number of players
#define NUM_PLAYERS 4

// Define the data structure for a bingo card
typedef struct {
    int numbers[CARD_WIDTH][CARD_HEIGHT];
    int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Define the data structure for a player
typedef struct {
    BingoCard card;
    int score;
} Player;

// Create a new bingo card
BingoCard create_card() {
    BingoCard card;

    // Generate random numbers for the card
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card.numbers[i][j] = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
        }
    }

    // Initialize the marked array to 0
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card.marked[i][j] = 0;
        }
    }

    return card;
}

// Print a bingo card
void print_card(BingoCard card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

// Mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Check if a bingo card has won
int check_win(BingoCard card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card.marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < CARD_HEIGHT; j++) {
        int count = 0;
        for (int i = 0; i < CARD_WIDTH; i++) {
            if (card.marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (i == j && card.marked[i][j] == 1) {
                count1++;
            }
        }
    }
    if (count1 == CARD_WIDTH) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (i + j == CARD_WIDTH - 1 && card.marked[i][j] == 1) {
                count2++;
            }
        }
    }
    if (count2 == CARD_WIDTH) {
        return 1;
    }

    return 0;
}

// Play a round of bingo
void play_round(Player *players, int num_players, int *winning_player) {
    // Generate a random number
    int number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;

    // Mark the number on each player's card
    for (int i = 0; i < num_players; i++) {
        mark_number(&players[i].card, number);
    }

    // Check if any players have won
    for (int i = 0; i < num_players; i++) {
        if (check_win(players[i].card)) {
            *winning_player = i;
            return;
        }
    }
}

// Play a game of bingo
void play_game(Player *players, int num_players) {
    int winning_player = -1;

    // Play rounds until a player wins
    while (winning_player == -1) {
        play_round(players, num_players, &winning_player);
    }

    // Print the winning player's score
    printf("Player %d won with a score of %d!\n", winning_player + 1, players[winning_player].score);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];

    // Create the bingo cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].card = create_card();
    }

    // Play the game
    play_game(players, NUM_PLAYERS);

    return 0;
}