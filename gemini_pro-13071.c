//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers for the bingo balls
#define MIN_BALL 1
#define MAX_BALL 75

// Define the bingo card data structure
typedef struct bingo_card {
    int numbers[CARD_SIZE][CARD_SIZE];
} bingo_card;

// Function to generate a random bingo card
void generate_card(bingo_card *card) {
    // Initialize the card with zeros
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
        }
    }

    // Generate a random number for each cell in the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number = (rand() % (MAX_BALL - MIN_BALL + 1)) + MIN_BALL;

            // Check if the number is already on the card
            while (card->numbers[i][j] == number) {
                number = (rand() % (MAX_BALL - MIN_BALL + 1)) + MIN_BALL;
            }

            // Set the number on the card
            card->numbers[i][j] = number;
        }
    }
}

// Function to print a bingo card
void print_card(bingo_card *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo card has won
int check_win(bingo_card *card, int ball) {
    // Check each row
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == ball) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check each column
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[j][i] == ball) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check each diagonal
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->numbers[i][i] == ball) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->numbers[i][CARD_SIZE - 1 - i] == ball) {
            count++;
        }
    }
    if (count == CARD_SIZE) {
        return 1;
    }

    // No win
    return 0;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the bingo cards
    bingo_card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        generate_card(&cards[i]);
    }

    // Print the bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Card %d:\n", i + 1);
        print_card(&cards[i]);
        printf("\n");
    }

    // Draw the bingo balls
    int balls[MAX_BALL - MIN_BALL + 1];
    for (int i = 0; i < MAX_BALL - MIN_BALL + 1; i++) {
        balls[i] = i + MIN_BALL;
    }

    // Shuffle the balls
    for (int i = 0; i < MAX_BALL - MIN_BALL + 1; i++) {
        int j = rand() % (MAX_BALL - MIN_BALL + 1);

        int temp = balls[i];
        balls[i] = balls[j];
        balls[j] = temp;
    }

    // Play the bingo game
    int winners[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        winners[i] = 0;
    }

    for (int i = 0; i < MAX_BALL - MIN_BALL + 1; i++) {
        int ball = balls[i];

        printf("Ball: %d\n", ball);

        for (int j = 0; j < NUM_CARDS; j++) {
            if (!winners[j] && check_win(&cards[j], ball)) {
                winners[j] = 1;
                printf("Card %d wins!\n", j + 1);
            }
        }

        if (winners[0] && winners[1] && winners[2] && winners[3] && winners[4] && winners[5] && winners[6] && winners[7] && winners[8] && winners[9]) {
            break;
        }
    }

    return 0;
}