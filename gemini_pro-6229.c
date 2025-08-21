//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers on the bingo card
#define MIN_NUM 1
#define MAX_NUM 75

// Create a bingo card
int** create_card() {
    // Allocate memory for the bingo card
    int** card = (int**)malloc(CARD_SIZE * sizeof(int*));
    for (int i = 0; i < CARD_SIZE; i++) {
        card[i] = (int*)malloc(CARD_SIZE * sizeof(int));
    }

    // Fill the bingo card with random numbers
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card[i][j] = (rand() % (MAX_NUM - MIN_NUM + 1)) + MIN_NUM;
        }
    }

    return card;
}

// Print a bingo card
void print_card(int** card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Check if a bingo card has won
int check_card(int** card, int* numbers) {
    // Check if all the numbers in a row have been called
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            for (int k = 0; k < 5; k++) {
                if (card[i][j] == numbers[k]) {
                    count++;
                }
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check if all the numbers in a column have been called
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            for (int k = 0; k < 5; k++) {
                if (card[j][i] == numbers[k]) {
                    count++;
                }
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check if all the numbers in a diagonal have been called
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int k = 0; k < 5; k++) {
            if (card[i][i] == numbers[k]) {
                count++;
            }
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0, j = CARD_SIZE - 1; i < CARD_SIZE; i++, j--) {
        for (int k = 0; k < 5; k++) {
            if (card[i][j] == numbers[k]) {
                count++;
            }
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    return 0;
}

// Play a game of bingo
void play_bingo() {
    // Create a deck of numbers
    int deck[MAX_NUM - MIN_NUM + 1];
    for (int i = 0; i < MAX_NUM - MIN_NUM + 1; i++) {
        deck[i] = i + MIN_NUM;
    }

    // Shuffle the deck of numbers
    for (int i = 0; i < MAX_NUM - MIN_NUM + 1; i++) {
        int j = rand() % (MAX_NUM - MIN_NUM + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Create a set of bingo cards
    int** cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i] = create_card();
    }

    // Print the bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Bingo card %d:\n", i + 1);
        print_card(cards[i]);
        printf("\n");
    }

    // Draw numbers until a bingo card wins
    int numbers[CARD_SIZE];
    int num_drawn = 0;
    while (num_drawn < CARD_SIZE) {
        // Draw a number from the deck
        int number = deck[num_drawn];

        // Print the number
        printf("Number drawn: %d\n", number);

        // Check if any of the bingo cards have won
        for (int i = 0; i < NUM_CARDS; i++) {
            if (check_card(cards[i], numbers)) {
                // Print the winning bingo card
                printf("Bingo card %d has won!\n", i + 1);
                print_card(cards[i]);
                return;
            }
        }

        // Add the number to the list of drawn numbers
        numbers[num_drawn] = number;

        // Increment the number of drawn numbers
        num_drawn++;
    }

    // No bingo card won
    printf("No bingo card won.\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play a game of bingo
    play_bingo();

    return 0;
}