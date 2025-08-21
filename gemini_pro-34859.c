//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 5
#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
    int number;
    int marked;
} Square;

typedef struct {
    Square squares[NUM_ROWS][NUM_COLS];
    int marked_rows;
    int marked_cols;
    int marked_diagonals;
} Card;

void print_card(Card* card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            Square square = card->squares[i][j];
            if (square.marked) {
                printf(" X ");
            } else {
                printf("%2d ", square.number);
            }
        }
        printf("\n");
    }
}

int check_card(Card* card) {
    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int marked_count = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->squares[i][j].marked) {
                marked_count++;
            }
        }
        if (marked_count == NUM_COLS) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < NUM_COLS; j++) {
        int marked_count = 0;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (card->squares[i][j].marked) {
                marked_count++;
            }
        }
        if (marked_count == NUM_ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int marked_count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        if (card->squares[i][i].marked) {
            marked_count++;
        }
    }
    if (marked_count == NUM_ROWS) {
        return 1;
    }

    marked_count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        if (card->squares[i][NUM_COLS - i - 1].marked) {
            marked_count++;
        }
    }
    if (marked_count == NUM_ROWS) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create a deck of balls
    int deck[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        deck[i] = i + 1;
    }

    // Shuffle the deck
    for (int i = 0; i < NUM_BALLS; i++) {
        int j = rand() % NUM_BALLS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Create a set of cards
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        // Generate unique numbers for each card
        int numbers[NUM_ROWS * NUM_COLS];
        for (int j = 0; j < NUM_ROWS * NUM_COLS; j++) {
            int number;
            do {
                number = rand() % NUM_BALLS + 1;
            } while (numbers[number - 1] != 0);
            numbers[number - 1] = 1;
        }

        // Fill in the card with the generated numbers
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                cards[i].squares[j][k].number = numbers[j * NUM_COLS + k];
                cards[i].squares[j][k].marked = 0;
            }
        }
    }

    // Draw balls until a card wins
    int ball_index = 0;
    int winning_card = -1;
    while (winning_card == -1) {
        // Draw a ball
        int ball = deck[ball_index++];

        // Mark the ball on all cards
        for (int i = 0; i < NUM_CARDS; i++) {
            for (int j = 0; j < NUM_ROWS; j++) {
                for (int k = 0; k < NUM_COLS; k++) {
                    if (cards[i].squares[j][k].number == ball) {
                        cards[i].squares[j][k].marked = 1;
                    }
                }
            }
        }

        // Check if any card has won
        for (int i = 0; i < NUM_CARDS; i++) {
            if (check_card(&cards[i])) {
                winning_card = i;
                break;
            }
        }
    }

    // Print the winning card
    printf("Winning card:\n");
    print_card(&cards[winning_card]);

    return 0;
}