//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int cards_won;
} BingoCard;

void initialize_card(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = 0;
    }
    card->cards_won = 0;
}

void mark_card(BingoCard *card, int num) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == num) {
            card->numbers[i] = -1;
        }
    }
}

int check_card(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] != -1) {
            return 0;
        }
    }
    return 1;
}

int main() {
    BingoCard card;
    initialize_card(&card);

    // Generate random numbers for each round
    srand(time(NULL));
    for (int round = 0; round < 10; round++) {
        int numbers[MAX_NUM];
        for (int i = 0; i < MAX_NUM; i++) {
            numbers[i] = rand() % MAX_NUM + 1;
        }

        // Mark the card
        for (int i = 0; i < MAX_NUM; i++) {
            mark_card(&card, numbers[i]);
        }

        // Check if the card has won
        if (check_card(&card)) {
            printf("You have won! Round %d\n", round);
            card.cards_won++;
        }
    }

    // Print the number of cards won
    printf("Total cards won: %d\n", card.cards_won);

    return 0;
}