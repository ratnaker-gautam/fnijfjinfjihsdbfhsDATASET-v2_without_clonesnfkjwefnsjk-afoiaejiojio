//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_BALLS 75
#define NUM_BINGO_CARDS 5

typedef struct {
    int numbers[5][5];
    int marked[5][5];
} BingoCard;

void print_bingo_card(BingoCard card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%2d ", card.numbers[i][j]);
        }
        printf("\n");
    }
}

int check_for_bingo(BingoCard card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (card.marked[i][j]) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 5; j++) {
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (card.marked[i][j]) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < 5; i++) {
        if (card.marked[i][i]) {
            count1++;
        }
        if (card.marked[i][4 - i]) {
            count2++;
        }
    }
    if (count1 == 5 || count2 == 5) {
        return 1;
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo cards
    BingoCard cards[NUM_BINGO_CARDS];
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        // Generate the numbers for the card
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i].numbers[j][k] = rand() % NUM_BINGO_BALLS + 1;
            }
        }

        // Mark the numbers as unmarked
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i].marked[j][k] = 0;
            }
        }
    }

    // Print the bingo cards
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        printf("Bingo card %d:\n", i + 1);
        print_bingo_card(cards[i]);
        printf("\n");
    }

    // Draw the bingo balls
    int drawn_balls[NUM_BINGO_BALLS];
    for (int i = 0; i < NUM_BINGO_BALLS; i++) {
        drawn_balls[i] = 0;
    }

    int ball_number = 0;
    while (ball_number < NUM_BINGO_BALLS) {
        // Draw a random ball
        int ball = rand() % NUM_BINGO_BALLS + 1;

        // Check if the ball has already been drawn
        if (drawn_balls[ball - 1] == 0) {
            drawn_balls[ball - 1] = 1;
            ball_number++;

            // Mark the ball on the bingo cards
            for (int i = 0; i < NUM_BINGO_CARDS; i++) {
                for (int j = 0; j < 5; j++) {
                    for (int k = 0; k < 5; k++) {
                        if (cards[i].numbers[j][k] == ball) {
                            cards[i].marked[j][k] = 1;
                        }
                    }
                }
            }

            // Check for bingo
            for (int i = 0; i < NUM_BINGO_CARDS; i++) {
                if (check_for_bingo(cards[i])) {
                    printf("Bingo on card %d!\n", i + 1);
                    return 0;
                }
            }
        }
    }

    // No bingo was found
    printf("No bingo was found.\n");
    return 0;
}