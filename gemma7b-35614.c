//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARDS 10

struct BingoCard {
    int numbers[5][5];
    int markedNumbers[25];
    int wins;
};

void initializeBingoCard(struct BingoCard *card) {
    card->wins = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            card->numbers[r][c] = 0;
            card->markedNumbers[r * 5 + c] = 0;
        }
    }
}

void markNumber(struct BingoCard *card, int number) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (card->numbers[r][c] == number) {
                card->markedNumbers[r * 5 + c] = 1;
            }
        }
    }
}

int checkBingo(struct BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        if (card->markedNumbers[i] == 5) {
            return 1;
        }
    }

    return 0;
}

int main() {
    struct BingoCard cards[MAX_BINGO_CARDS];
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    // Simulate bingo draw
    for (int i = 0; i < 10; i++) {
        int number = rand() % 25 + 1;
        for (int j = 0; j < MAX_BINGO_CARDS; j++) {
            markNumber(&cards[j], number);
        }

        // Check if anyone won
        for (int j = 0; j < MAX_BINGO_CARDS; j++) {
            if (checkBingo(&cards[j]) == 1) {
                printf("Bingo! Card %d won!\n", j);
                cards[j].wins++;
            }
        }
    }

    // Print final results
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        printf("Card %d won %d times!\n", i, cards[i].wins);
    }

    return 0;
}