//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_NUMBERS 75
#define NUM_CARDS 4
#define ROWS 5
#define COLUMNS 5

typedef struct BingoCard {
    int matrix[ROWS][COLUMNS];
} BingoCard;

void printBingoCard(BingoCard card) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            printf("%d ", card.matrix[i][j]);
        }
        printf("\n");
    }
}

void generateRandomBingoCard(BingoCard *card) {
    int i, j, number;
    int numbers[NUM_BINGO_NUMBERS];

    // Initialize the numbers array to 0
    for (i = 0; i < NUM_BINGO_NUMBERS; i++) {
        numbers[i] = 0;
    }

    // Generate the random numbers
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            do {
                number = rand() % NUM_BINGO_NUMBERS + 1;
            } while (numbers[number - 1] != 0);

            numbers[number - 1] = 1;
            card->matrix[i][j] = number;
        }
    }
}

void generateRandomBingoCards(BingoCard *cards, int num_cards) {
    int i;

    for (i = 0; i < num_cards; i++) {
        generateRandomBingoCard(&cards[i]);
    }
}

void playBingo(BingoCard cards[], int num_cards) {
    int i, j, number, num_winners, winner, num_calls;
    int called_numbers[NUM_BINGO_NUMBERS];

    // Initialize the called numbers array to 0
    for (i = 0; i < NUM_BINGO_NUMBERS; i++) {
        called_numbers[i] = 0;
    }

    // Play the game
    num_winners = 0;
    num_calls = 0;
    while (num_winners < num_cards) {
        // Draw a random number
        do {
            number = rand() % NUM_BINGO_NUMBERS + 1;
        } while (called_numbers[number - 1] != 0);

        called_numbers[number - 1] = 1;

        // Check if any cards have won
        for (i = 0; i < num_cards; i++) {
            winner = 1;
            for (j = 0; j < ROWS; j++) {
                if (cards[i].matrix[j][0] == 0 || cards[i].matrix[j][1] == 0 || cards[i].matrix[j][2] == 0 || cards[i].matrix[j][3] == 0 || cards[i].matrix[j][4] == 0) {
                    winner = 0;
                }
            }
            for (j = 0; j < COLUMNS; j++) {
                if (cards[i].matrix[0][j] == 0 || cards[i].matrix[1][j] == 0 || cards[i].matrix[2][j] == 0 || cards[i].matrix[3][j] == 0 || cards[i].matrix[4][j] == 0) {
                    winner = 0;
                }
            }
            if (cards[i].matrix[0][0] == 0 || cards[i].matrix[1][1] == 0 || cards[i].matrix[2][2] == 0 || cards[i].matrix[3][3] == 0 || cards[i].matrix[4][4] == 0) {
                winner = 0;
            }
            if (cards[i].matrix[0][4] == 0 || cards[i].matrix[1][3] == 0 || cards[i].matrix[2][2] == 0 || cards[i].matrix[3][1] == 0 || cards[i].matrix[4][0] == 0) {
                winner = 0;
            }
            if (winner) {
                num_winners++;
                printf("Card %d has won after %d calls!\n", i, num_calls);
            }
        }

        num_calls++;
    }
}

int main(void) {
    BingoCard cards[NUM_CARDS];

    generateRandomBingoCards(cards, NUM_CARDS);

    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Card %d:\n", i);
        printBingoCard(cards[i]);
    }

    playBingo(cards, NUM_CARDS);

    return 0;
}