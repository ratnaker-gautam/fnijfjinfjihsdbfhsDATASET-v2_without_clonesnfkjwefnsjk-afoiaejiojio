//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the maximum number of balls that can be drawn
#define MAX_BALLS 75

// Define the bingo card data type
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marks[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Function to initialize the bingo card
void init_card(BingoCard *card) {
    // Initialize the numbers array
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
        }
    }

    // Initialize the marks array
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->marks[i][j] = 0;
        }
    }
}

// Function to generate a random bingo card
void generate_card(BingoCard *card) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random number for each cell in the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = rand() % MAX_BALLS + 1;
        }
    }
}

// Function to print the bingo card
void print_card(BingoCard *card) {
    // Print the header
    printf("  B  I  N  G  O\n");

    // Print the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to draw a random ball
int draw_ball() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random number between 1 and MAX_BALLS
    return rand() % MAX_BALLS + 1;
}

// Function to mark a number on the bingo card
void mark_number(BingoCard *card, int number) {
    // Find the number in the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                // Mark the number
                card->marks[i][j] = 1;
            }
        }
    }
}

// Function to check if the bingo card is a winner
int is_winner(BingoCard *card) {
    // Check if there is a winning row
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marks[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check if there is a winning column
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card->marks[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check if there is a winning diagonal
    int count1 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marks[i][i] == 1) {
            count1++;
        }
    }
    if (count1 == CARD_SIZE) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marks[i][CARD_SIZE - i - 1] == 1) {
            count2++;
        }
    }
    if (count2 == CARD_SIZE) {
        return 1;
    }

    // No winning combination found
    return 0;
}

// Main function
int main() {
    // Create a bingo card
    BingoCard card;

    // Initialize the bingo card
    init_card(&card);

    // Generate a random bingo card
    generate_card(&card);

    // Print the bingo card
    print_card(&card);

    // Draw balls until the bingo card is a winner
    int balls_drawn = 0;
    while (!is_winner(&card)) {
        // Draw a random ball
        int ball = draw_ball();

        // Mark the number on the bingo card
        mark_number(&card, ball);

        // Print the ball
        printf("Ball drawn: %d\n", ball);

        // Print the bingo card
        print_card(&card);

        // Increment the number of balls drawn
        balls_drawn++;
    }

    // Print the winning message
    printf("Bingo! The card won after %d balls drawn.\n", balls_drawn);

    return 0;
}