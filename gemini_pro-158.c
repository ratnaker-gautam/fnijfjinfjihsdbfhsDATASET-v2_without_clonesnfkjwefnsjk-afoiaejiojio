//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 4

typedef struct {
    int numbers[NUM_BALLS];
    int marked[NUM_BALLS];
} card;

void print_card(card c) {
    for (int i = 0; i < NUM_BALLS; i++) {
        if (c.marked[i]) {
            printf("X ");
        } else {
            printf("%2d ", c.numbers[i]);
        }
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int check_card(card c) {
    // Check rows
    for (int i = 0; i < NUM_BALLS; i += 5) {
        if (c.marked[i] && c.marked[i + 1] && c.marked[i + 2] && c.marked[i + 3] && c.marked[i + 4]) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        if (c.marked[i] && c.marked[i + 5] && c.marked[i + 10] && c.marked[i + 15] && c.marked[i + 20]) {
            return 1;
        }
    }

    // Check diagonals
    if (c.marked[0] && c.marked[6] && c.marked[12] && c.marked[18] && c.marked[24]) {
        return 1;
    }
    if (c.marked[4] && c.marked[8] && c.marked[12] && c.marked[16] && c.marked[20]) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create cards
    card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        // Generate unique numbers for each card
        int numbers[NUM_BALLS];
        for (int j = 0; j < NUM_BALLS; j++) {
            numbers[j] = j + 1;
        }
        for (int j = 0; j < NUM_BALLS; j++) {
            int r = rand() % (NUM_BALLS - j);
            int temp = numbers[j];
            numbers[j] = numbers[r];
            numbers[r] = temp;
        }
        for (int j = 0; j < NUM_BALLS; j++) {
            cards[i].numbers[j] = numbers[j];
            cards[i].marked[j] = 0;
        }
    }

    // Draw balls
    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = i + 1;
    }
    for (int i = 0; i < NUM_BALLS; i++) {
        int r = rand() % (NUM_BALLS - i);
        int temp = balls[i];
        balls[i] = balls[r];
        balls[r] = temp;
    }

    // Play game
    int winner = -1;
    int num_balls_drawn = 0;
    while (winner == -1) {
        // Draw a ball
        int ball = balls[num_balls_drawn++];

        // Mark the ball on all cards
        for (int i = 0; i < NUM_CARDS; i++) {
            for (int j = 0; j < NUM_BALLS; j++) {
                if (cards[i].numbers[j] == ball) {
                    cards[i].marked[j] = 1;
                }
            }
        }

        // Check if any card has won
        for (int i = 0; i < NUM_CARDS; i++) {
            if (check_card(cards[i])) {
                winner = i;
            }
        }
    }

    // Print winning card
    printf("Winning card:\n");
    print_card(cards[winner]);

    return 0;
}