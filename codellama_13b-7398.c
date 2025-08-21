//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: creative
/*
 * C Bingo Simulator
 *
 * This program simulates a game of bingo, where a player must mark off the numbers
 * on a bingo card as they are called out by the game master.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_CARD_SIZE 5
#define BINGO_CARD_LENGTH 15
#define BINGO_NUM_CARDS 5

// Struct for a bingo card
typedef struct {
    int numbers[BINGO_CARD_SIZE][BINGO_CARD_LENGTH];
    int num_marked;
    int has_won;
} bingo_card_t;

// Function to generate a random number
int rand_num(int min, int max) {
    return min + (int)(((double)rand() / RAND_MAX) * (max - min + 1));
}

// Function to generate a random bingo card
void generate_bingo_card(bingo_card_t *card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_LENGTH; j++) {
            card->numbers[i][j] = rand_num(1, 90);
        }
    }
}

// Function to check if a card has won
void check_win(bingo_card_t *card) {
    // Check rows
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_CARD_LENGTH; j++) {
            if (card->numbers[i][j] == 0) {
                count++;
            }
        }
        if (count == BINGO_CARD_LENGTH) {
            card->has_won = 1;
            break;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_CARD_LENGTH; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_CARD_SIZE; i++) {
            if (card->numbers[i][j] == 0) {
                count++;
            }
        }
        if (count == BINGO_CARD_SIZE) {
            card->has_won = 1;
            break;
        }
    }

    // Check diagonals
    int count = 0;
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        if (card->numbers[i][i] == 0) {
            count++;
        }
    }
    if (count == BINGO_CARD_SIZE) {
        card->has_won = 1;
    }

    count = 0;
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        if (card->numbers[i][BINGO_CARD_SIZE - i - 1] == 0) {
            count++;
        }
    }
    if (count == BINGO_CARD_SIZE) {
        card->has_won = 1;
    }
}

// Function to mark a number on a card
void mark_number(bingo_card_t *card, int num) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_LENGTH; j++) {
            if (card->numbers[i][j] == num) {
                card->numbers[i][j] = 0;
                card->num_marked++;
                break;
            }
        }
    }
}

int main() {
    // Generate bingo cards
    bingo_card_t cards[BINGO_NUM_CARDS];
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        generate_bingo_card(&cards[i]);
    }

    // Call out numbers
    int num_called = 0;
    while (num_called < 75) {
        int num = rand_num(1, 90);
        for (int i = 0; i < BINGO_NUM_CARDS; i++) {
            mark_number(&cards[i], num);
        }
        num_called++;
    }

    // Check if anyone has won
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        check_win(&cards[i]);
    }

    // Print out the winning card
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        if (cards[i].has_won) {
            printf("Card %d has won!\n", i + 1);
            break;
        }
    }

    return 0;
}