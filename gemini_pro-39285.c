//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_BALLS 75
#define NUM_CARDS 100

typedef struct {
    int num;
    int marked;
} Cell;

typedef struct {
    Cell cells[5][5];
    int num_marks;
    int won;
} Card;

void print_card(Card *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->cells[i][j].marked) {
                printf("[X]");
            } else {
                printf("[ ]");
            }
        }
        printf("\n");
    }
}

int check_for_win(Card *card) {
    // Check for horizontal wins
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (card->cells[i][j].marked) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < 5; j++) {
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (card->cells[i][j].marked) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (card->cells[i][i].marked) {
            count++;
        }
    }
    if (count == 5) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < 5; i++) {
        if (card->cells[i][4-i].marked) {
            count++;
        }
    }
    if (count == 5) {
        return 1;
    }

    return 0;
}

int main() {
    // Create the bingo cards
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        // Generate random numbers for the card
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i].cells[j][k].num = rand() % NUM_BALLS + 1;
                cards[i].cells[j][k].marked = 0;
            }
        }
        cards[i].num_marks = 0;
        cards[i].won = 0;
    }

    // Create the bingo balls
    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = i + 1;
    }

    // Shuffle the bingo balls
    for (int i = 0; i < NUM_BALLS; i++) {
        int j = rand() % NUM_BALLS;
        int temp = balls[i];
        balls[i] = balls[j];
        balls[j] = temp;
    }

    // Play the game
    int ball_index = 0;
    while (ball_index < NUM_BALLS) {
        // Draw the next ball
        int ball = balls[ball_index];
        printf("Ball %d drawn\n", ball);
        ball_index++;

        // Mark the ball on all the cards
        for (int i = 0; i < NUM_CARDS; i++) {
            for (int j = 0; j < 5; j++) {
                for (int k = 0; k < 5; k++) {
                    if (cards[i].cells[j][k].num == ball) {
                        cards[i].cells[j][k].marked = 1;
                        cards[i].num_marks++;
                    }
                }
            }
        }

        // Check for winners
        for (int i = 0; i < NUM_CARDS; i++) {
            if (cards[i].won) {
                continue;
            }

            if (check_for_win(&cards[i])) {
                cards[i].won = 1;
                printf("Card %d wins!\n", i);
                print_card(&cards[i]);
            }
        }
    }

    return 0;
}