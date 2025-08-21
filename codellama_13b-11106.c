//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BINGO_CARDS 5
#define NUM_BINGO_CELLS 25

// Struct for Bingo Card
typedef struct {
    int numbers[NUM_BINGO_CELLS];
    int num_numbers;
    int row_sums[5];
    int col_sums[5];
    int diag_sums[2];
    int card_sum;
} BingoCard;

// Function to print a Bingo Card
void print_card(BingoCard* card) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (i % 5 == 0) {
            printf("\n");
        }
        printf("%2d ", card->numbers[i]);
    }
}

// Function to check if a number is on a Bingo Card
int check_number(BingoCard* card, int number) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to check for a row or column sum
int check_sum(BingoCard* card, int sum) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->row_sums[i] == sum || card->col_sums[i] == sum) {
            return 1;
        }
    }
    return 0;
}

// Function to check for a diagonal sum
int check_diagonal_sum(BingoCard* card, int sum) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->diag_sums[i] == sum) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a card has won
int check_win(BingoCard* card) {
    // Check if the card has a row or column sum
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->row_sums[i] == card->card_sum || card->col_sums[i] == card->card_sum) {
            return 1;
        }
    }
    // Check if the card has a diagonal sum
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->diag_sums[i] == card->card_sum) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create an array of Bingo Cards
    BingoCard cards[NUM_BINGO_CARDS];

    // Initialize each card with random numbers
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].numbers[j] = rand() % 100 + 1;
        }
    }

    // Calculate the sums for each card
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].row_sums[j] = 0;
            cards[i].col_sums[j] = 0;
            cards[i].diag_sums[j] = 0;
        }
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].row_sums[j] += cards[i].numbers[j];
            cards[i].col_sums[j] += cards[i].numbers[j];
            cards[i].diag_sums[j] += cards[i].numbers[j];
        }
        cards[i].card_sum = 0;
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].card_sum += cards[i].numbers[j];
        }
    }

    // Play the game
    int num_winners = 0;
    while (num_winners < NUM_BINGO_CARDS) {
        // Draw a number
        int number = rand() % 100 + 1;

        // Check if a card has the number
        for (int i = 0; i < NUM_BINGO_CARDS; i++) {
            if (check_number(&cards[i], number)) {
                // Mark the number on the card
                cards[i].numbers[number - 1] = -1;

                // Check if the card has won
                if (check_win(&cards[i])) {
                    // Print the winning card
                    printf("The winner is card %d!\n", i);
                    print_card(&cards[i]);
                    num_winners++;
                }
            }
        }
    }

    return 0;
}