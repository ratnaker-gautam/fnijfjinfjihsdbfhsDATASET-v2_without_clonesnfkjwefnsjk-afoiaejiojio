//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card size
#define CARD_SIZE 5

// Maximum number on a bingo card
#define MAX_NUMBER 75

// Number of players
#define NUM_PLAYERS 4

// Bingo card struct
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Player struct
typedef struct {
    BingoCard card;
    int score;
} Player;

// Function to generate a random bingo card
void generate_card(BingoCard *card) {
    int i, j, k;

    // Generate a random number for each cell
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = rand() % MAX_NUMBER + 1;
        }
    }

    // Sort the numbers in each row
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE - 1; j++) {
            for (k = j + 1; k < CARD_SIZE; k++) {
                if (card->numbers[i][j] > card->numbers[i][k]) {
                    int temp = card->numbers[i][j];
                    card->numbers[i][j] = card->numbers[i][k];
                    card->numbers[i][k] = temp;
                }
            }
        }
    }

    // Mark the center cell as free
    card->marked[2][2] = 1;
}

// Function to print a bingo card
void print_card(BingoCard *card) {
    int i, j;

    printf("===================\n");
    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            printf("| %2d ", card->numbers[i][j]);
        }
        printf("|\n");
    }
    printf("===================\n");
}

// Function to check if a number is on a bingo card
int check_number(BingoCard *card, int number) {
    int i, j;

    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                return 1;
            }
        }
    }

    return 0;
}

// Function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    int i, j;

    for (i = 0; i < CARD_SIZE; i++) {
        for (j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a bingo card has won
int check_win(BingoCard *card) {
    int i, j;

    // Check rows
    for (i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (i = 0; i < CARD_SIZE; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count = 0;
    for (i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i]) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    count = 0;
    for (i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][CARD_SIZE - 1 - i]) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    return 0;
}

// Function to play a bingo game
void play_bingo() {
    // Create the players
    Player players[NUM_PLAYERS];

    // Generate a bingo card for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        generate_card(&players[i].card);
    }

    // Print the bingo cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's card:\n", i + 1);
        print_card(&players[i].card);
    }

    // Generate the numbers
    int numbers[MAX_NUMBER];
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (int i = 0; i < MAX_NUMBER; i++) {
        int j = rand() % MAX_NUMBER;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Play the game
    int number_index = 0;
    while (number_index < MAX_NUMBER) {
        // Get the next number
        int number = numbers[number_index++];

        // Check if the number is on any of the players' cards
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_number(&players[i].card, number)) {
                // Mark the number on the player's card
                mark_number(&players[i].card, number);

                // Check if the player has won
                if (check_win(&players[i].card)) {
                    // The player has won!
                    players[i].score++;
                    printf("Player %d has won!\n", i + 1);
                }
            }
        }
    }

    // Print the final scores
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's final score: %d\n", i + 1, players[i].score);
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Play the bingo game
    play_bingo();

    return 0;
}