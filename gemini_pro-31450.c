//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75
#define BINGO_NUMBERS_PER_ROW 5
#define BINGO_NUMBERS_PER_COL 5

typedef struct {
    int numbers[BINGO_NUMBERS];
    int marked[BINGO_NUMBERS];
    int marked_count;
} BingoCard;

void create_bingo_card(BingoCard *card) {
    int i, j, k;

    // Initialize the card with random numbers
    for (i = 0; i < BINGO_NUMBERS; i++) {
        card->numbers[i] = i + 1;
    }

    // Shuffle the card
    for (i = 0; i < BINGO_NUMBERS; i++) {
        j = rand() % BINGO_NUMBERS;
        k = card->numbers[i];
        card->numbers[i] = card->numbers[j];
        card->numbers[j] = k;
    }

    // Initialize the marked array
    for (i = 0; i < BINGO_NUMBERS; i++) {
        card->marked[i] = 0;
    }

    // Mark the free space
    card->marked[12] = 1;
    card->marked_count = 1;
}

void print_bingo_card(BingoCard *card) {
    int i, j;

    // Print the card
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[card->numbers[i * BINGO_NUMBERS_PER_ROW + j] - 1]) {
                printf(" X ");
            } else {
                printf(" %2d ", card->numbers[i * BINGO_NUMBERS_PER_ROW + j]);
            }
        }
        printf("\n");
    }
}

int check_bingo_card(BingoCard *card) {
    int i, j, k;

    // Check rows
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[card->numbers[i * BINGO_NUMBERS_PER_ROW + j] - 1]) {
                break;
            }
        }
        if (j == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[card->numbers[j * BINGO_NUMBERS_PER_COL + i] - 1]) {
                break;
            }
        }
        if (j == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    for (i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[card->numbers[i * BINGO_NUMBERS_PER_ROW + i] - 1]) {
            break;
        }
    }
    if (i == BINGO_SIZE) {
        return 1;
    }

    for (i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[card->numbers[i * BINGO_NUMBERS_PER_ROW + BINGO_SIZE - 1 - i] - 1]) {
            break;
        }
    }
    if (i == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    int i, j, k;
    int numbers[BINGO_NUMBERS];

    // Initialize the numbers array
    for (i = 0; i < BINGO_NUMBERS; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (i = 0; i < BINGO_NUMBERS; i++) {
        j = rand() % BINGO_NUMBERS;
        k = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = k;
    }

    // Create the bingo card
    create_bingo_card(&card);

    // Print the bingo card
    printf("Bingo Card:\n");
    print_bingo_card(&card);

    // Draw the numbers
    printf("Drawing numbers:\n");
    for (i = 0; i < BINGO_NUMBERS; i++) {
        printf("%2d ", numbers[i]);

        // Check the bingo card
        for (j = 0; j < BINGO_NUMBERS; j++) {
            if (card.numbers[j] == numbers[i]) {
                card.marked[j] = 1;
                card.marked_count++;
                break;
            }
        }

        // Print the bingo card
        print_bingo_card(&card);

        // Check for bingo
        if (card.marked_count >= BINGO_NUMBERS_PER_ROW * BINGO_NUMBERS_PER_COL) {
            if (check_bingo_card(&card)) {
                printf("Bingo!\n");
            }
        }
    }

    return 0;
}