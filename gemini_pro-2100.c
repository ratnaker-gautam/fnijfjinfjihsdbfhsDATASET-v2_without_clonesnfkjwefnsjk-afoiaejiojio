//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

// Bingo card structure
typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function to check if a card has won
int check_win(BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
    }
    if (count1 == BINGO_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][BINGO_SIZE - 1 - i]) {
            count2++;
        }
    }
    if (count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

// Function to print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random bingo number
int generate_random_number() {
    return (rand() % BINGO_NUMBERS) + 1;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;

    // Generate random numbers for the card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = generate_random_number();
        }
    }

    // Print the card
    printf("Your bingo card:\n");
    print_card(&card);

    // Play the game
    int number;
    while (1) {
        // Generate a random number
        number = generate_random_number();

        // Check if the number is on the card
        int found = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.numbers[i][j] == number) {
                    // Mark the number as found
                    card.marked[i][j] = 1;
                    found = 1;
                    break;
                }
            }
            if (found) {
                break;
            }
        }

        // Print the number
        printf("Number drawn: %d\n", number);

        // Check if the card has won
        if (check_win(&card)) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}