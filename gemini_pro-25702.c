//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Create a struct to represent a bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Function to initialize a bingo card
void init_card(BingoCard *card) {
    // Set all numbers to 0
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }

    // Generate random numbers for the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number = rand() % NUM_BALLS + 1;
            while (card->numbers[i][j] == number) {
                number = rand() % NUM_BALLS + 1;
            }
            card->numbers[i][j] = number;
        }
    }
}

// Function to print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is on the bingo card
int check_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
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

// Function to check if a bingo card has won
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
    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i] == 1) {
            count1++;
        }
        if (card->marked[i][CARD_SIZE - i - 1] == 1) {
            count2++;
        }
    }
    if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
        return 1;
    }

    return 0;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;

    // Initialize the bingo card
    init_card(&card);

    // Print the bingo card
    printf("Bingo Card:\n");
    print_card(&card);

    // Draw balls until someone wins
    int balls_drawn = 0;
    int winning_number = 0;
    while (balls_drawn < NUM_BALLS) {
        // Draw a ball
        int ball = rand() % NUM_BALLS + 1;

        // Check if the ball is on the bingo card
        if (check_number(&card, ball)) {
            // Mark the ball on the bingo card
            mark_number(&card, ball);

            // Check if the bingo card has won
            if (check_win(&card)) {
                // The bingo card has won!
                winning_number = ball;
                break;
            }
        }

        // Increment the number of balls drawn
        balls_drawn++;
    }

    // Print the winning number
    printf("Winning number: %d\n", winning_number);

    return 0;
}