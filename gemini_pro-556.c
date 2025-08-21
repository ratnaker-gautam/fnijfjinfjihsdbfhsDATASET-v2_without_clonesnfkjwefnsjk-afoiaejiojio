//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_DRAWS 24
#define NUM_WINNERS 5

typedef struct {
    int number;
    int drawn;
} ball_t;

typedef struct {
    int numbers[NUM_DRAWS];
    int matches[NUM_WINNERS];
} card_t;

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create the bingo balls.
    ball_t balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].number = i + 1;
        balls[i].drawn = 0;
    }

    // Create the bingo cards.
    card_t cards[NUM_WINNERS];
    for (int i = 0; i < NUM_WINNERS; i++) {
        // Generate the card numbers.
        for (int j = 0; j < NUM_DRAWS; j++) {
            int number;
            do {
                number = rand() % NUM_BALLS + 1;
            } while (cards[i].numbers[j] == number);
            cards[i].numbers[j] = number;
        }

        // Initialize the match counts.
        for (int j = 0; j < NUM_WINNERS; j++) {
            cards[i].matches[j] = 0;
        }
    }

    // Draw the bingo balls.
    int drawn_balls[NUM_DRAWS];
    for (int i = 0; i < NUM_DRAWS; i++) {
        // Draw a random ball.
        int ball_index;
        do {
            ball_index = rand() % NUM_BALLS;
        } while (balls[ball_index].drawn);
        balls[ball_index].drawn = 1;

        // Add the ball to the drawn balls array.
        drawn_balls[i] = balls[ball_index].number;

        // Check for winners.
        for (int j = 0; j < NUM_WINNERS; j++) {
            // Check if the card has the drawn ball.
            for (int k = 0; k < NUM_DRAWS; k++) {
                if (cards[j].numbers[k] == drawn_balls[i]) {
                    // Increment the match count.
                    cards[j].matches[j]++;

                    // Check if the card has won.
                    if (cards[j].matches[j] == NUM_DRAWS) {
                        // Print the winning card.
                        printf("Card %d has won!\n", j + 1);
                        for (int l = 0; l < NUM_DRAWS; l++) {
                            printf("%d ", cards[j].numbers[l]);
                        }
                        printf("\n");

                        // Exit the program.
                        return 0;
                    }
                }
            }
        }
    }

    // No winners.
    printf("No winners.\n");

    return 0;
}