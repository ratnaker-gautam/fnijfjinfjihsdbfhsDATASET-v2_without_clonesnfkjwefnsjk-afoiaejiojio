//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct card {
    int value; // 0 to 3
    int matched; // 0 or 1
    int row; // 0 to 3
    int col; // 0 to 3
} Card;

void initDeck(Card deck[16]) {
    int i;
    for (i = 0; i < 16; i++) {
        deck[i].value = i + 1;
        deck[i].matched = 0;
    }
}

void shuffleDeck(Card deck[16]) {
    int i, j, temp;
    srand(time(NULL));
    for (i = 0; i < 16; i++) {
        j = rand() % 16;
        temp = deck[i].value;
        deck[i].value = deck[j].value;
        deck[j].value = temp;
    }
}

void printDeck(Card deck[16]) {
    int i;
    for (i = 0; i < 16; i++) {
        printf(" %d ", deck[i].value);
    }
    printf("\n");
}

void flipCard(Card deck[16], int row, int col) {
    if (row >= 0 && row < 4 && col >= 0 && col < 4) {
        deck[row * 4 + col].matched = 1;
    }
}

int checkMatch(Card deck[16]) {
    int i;
    for (i = 0; i < 16; i++) {
        if (deck[i].matched == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    Card deck[16];
    int choice, result;
    initDeck(deck);
    shuffleDeck(deck);

    while (1) {
        system("clear");
        printf("Welcome to Memory Game!\n");
        printDeck(deck);

        printf("\nChoose two cards: ");
        scanf("%d %d", &choice, &choice + 1);

        flipCard(deck, choice / 4, choice % 4);
        flipCard(deck, choice / 4, choice % 4 + 1);

        if (checkMatch(deck)) {
            printf("\nCongratulations! You win!\n");
            break;
        } else {
            printf("\nSorry, try again.\n");
        }
    }

    return 0;
}