//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of bingo cards to generate
#define NUM_CARDS 10

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the bingo card data structure
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Function to generate a random bingo card
BingoCard generate_card() {
    BingoCard card;

    // Initialize the card with zeros
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card.numbers[i][j] = 0;
            card.marked[i][j] = 0;
        }
    }

    // Generate random numbers for the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number;
            do {
                number = rand() % NUM_BALLS + 1;
            } while (card.numbers[i][j] != 0 && card.numbers[i][j] != number);
            card.numbers[i][j] = number;
        }
    }

    return card;
}

// Function to print a bingo card
void print_card(BingoCard card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%2d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

// Function to mark a number on a bingo card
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
int check_win(BingoCard card) {
    // Check rows
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card.marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card.marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count_diagonal1 = 0;
    int count_diagonal2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card.marked[i][i] == 1) {
            count_diagonal1++;
        }
        if (card.marked[i][CARD_SIZE - 1 - i] == 1) {
            count_diagonal2++;
        }
    }
    if (count_diagonal1 == CARD_SIZE || count_diagonal2 == CARD_SIZE) {
        return 1;
    }

    return 0;
}

// Function to play a bingo game
void play_bingo() {
    // Generate bingo cards
    BingoCard cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i] = generate_card();
    }

    // Draw balls
    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = i + 1;
    }

    // Shuffle balls
    for (int i = 0; i < NUM_BALLS; i++) {
        int j = rand() % NUM_BALLS;
        int temp = balls[i];
        balls[i] = balls[j];
        balls[j] = temp;
    }

    // Play the game
    int winner = -1;
    int num_balls_drawn = 0;
    while (winner == -1 && num_balls_drawn < NUM_BALLS) {
        // Draw a ball
        int ball = balls[num_balls_drawn];

        // Mark the ball on all cards
        for (int i = 0; i < NUM_CARDS; i++) {
            mark_number(&cards[i], ball);
        }

        // Check if any card has won
        for (int i = 0; i < NUM_CARDS; i++) {
            if (check_win(cards[i])) {
                winner = i;
                break;
            }
        }

        num_balls_drawn++;
    }

    // Print the winning card
    if (winner != -1) {
        printf("Card %d won after %d balls were drawn:\n", winner, num_balls_drawn);
        print_card(cards[winner]);
    } else {
        printf("No winner after %d balls were drawn.\n", NUM_BALLS);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the bingo game
    play_bingo();

    return 0;
}