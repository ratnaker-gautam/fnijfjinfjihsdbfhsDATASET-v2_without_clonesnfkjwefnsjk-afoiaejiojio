//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size and number range
#define CARD_SIZE 5
#define MIN_NUMBER 1
#define MAX_NUMBER 75

// Define the bingo card structure
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Generate a random bingo card
void generate_card(BingoCard *card) {
    // Seed the random number generator
    srand(time(NULL));

    // Fill the card with random numbers
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
        }
    }
}

// Print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Check if a card has won
int check_card(BingoCard *card, int number) {
    // Check each row
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check each column
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card->numbers[i][j] == number) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check the diagonals
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->numbers[i][i] == number) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->numbers[i][CARD_SIZE - 1 - i] == number) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    // No matches found
    return 0;
}

// Play a game of bingo
void play_bingo() {
    // Create a bingo card
    BingoCard card;
    generate_card(&card);

    // Print the bingo card
    printf("Your bingo card:\n");
    print_card(&card);

    // Draw numbers until someone wins
    int number;
    while (1) {
        // Draw a random number
        number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;

        // Check if the card has won
        if (check_card(&card, number)) {
            printf("You won!\n");
            break;
        }

        // Print the number that was drawn
        printf("Number drawn: %d\n", number);
    }
}

int main() {
    play_bingo();
    return 0;
}