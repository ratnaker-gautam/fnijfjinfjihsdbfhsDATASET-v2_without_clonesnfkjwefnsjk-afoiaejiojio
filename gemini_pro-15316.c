//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the range of numbers to use for the bingo balls
#define MIN_BALL 1
#define MAX_BALL 75

// Create a bingo card
int** create_card() {
    // Allocate memory for the card
    int** card = malloc(sizeof(int*) * CARD_SIZE);
    for (int i = 0; i < CARD_SIZE; i++) {
        card[i] = malloc(sizeof(int) * CARD_SIZE);
    }

    // Initialize the card with random numbers
    srand(time(NULL));
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card[i][j] = rand() % (MAX_BALL - MIN_BALL + 1) + MIN_BALL;
        }
    }

    // Return the card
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

// Check if a number is on a bingo card
int check_card(int** card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card[i][j] == number) {
                return 1;
            }
        }
    }

    return 0;
}

// Check if a bingo card has won
int check_win(int** card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card[i][j] == -1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card[i][i] == -1) {
            count1++;
        }
    }
    if (count1 == CARD_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card[i][CARD_SIZE - 1 - i] == -1) {
            count2++;
        }
    }
    if (count2 == CARD_SIZE) {
        return 1;
    }

    // No win yet
    return 0;
}

// Play a round of bingo
void play_round(int** cards[NUM_CARDS], int* balls) {
    // Draw a random bingo ball
    int ball = rand() % (MAX_BALL - MIN_BALL + 1) + MIN_BALL;

    // Add the ball to the list of drawn balls
    balls[ball - 1] = 1;

    // Check each card for the ball
    for (int i = 0; i < NUM_CARDS; i++) {
        if (check_card(cards[i], ball)) {
            // Mark the ball on the card
            for (int j = 0; j < CARD_SIZE; j++) {
                for (int k = 0; k < CARD_SIZE; k++) {
                    if (cards[i][j][k] == ball) {
                        cards[i][j][k] = -1;
                    }
                }
            }

            // Check if the card has won
            if (check_win(cards[i])) {
                // Print the winning card
                printf("Card %d has won!\n", i + 1);
                print_card(cards[i]);

                // Exit the game
                return;
            }
        }
    }
}

// Play a game of bingo
void play_game() {
    // Create a deck of bingo balls
    int balls[MAX_BALL - MIN_BALL + 1];
    for (int i = 0; i < MAX_BALL - MIN_BALL + 1; i++) {
        balls[i] = 0;
    }

    // Create a set of bingo cards
    int** cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i] = create_card();
    }

    // Play rounds of bingo until a card wins
    while (1) {
        play_round(cards, balls);
    }
}

// Main function
int main() {
    // Play a game of bingo
    play_game();

    return 0;
}