//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARDS 52

typedef struct {
    int number;
    int exposed;
} Card;

Card cards[MAX_CARDS];
int turns = 0;

void shuffleCards() {
    int i, j;
    for (i = MAX_CARDS - 1; i > 0; i--) {
        j = rand() % (i + 1);
        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void printCards() {
    int i;
    printf("Turn %d:\n", turns);
    for (i = 0; i < MAX_CARDS; i++) {
        printf("%d ", cards[i].number);
        if (cards[i].exposed)
            printf("*\n");
        else
            printf(" \n");
    }
}

int main() {
    shuffleCards();
    int i, j;
    int correct = 0;

    while (correct < MAX_CARDS / 2) {
        turns++;
        printCards();
        printf("Turn %d\n", turns);

        printf("Guess a card's number (0-51): ");
        scanf("%d", &j);

        for (i = 0; i < MAX_CARDS; i++) {
            if (cards[i].number == j &&!cards[i].exposed) {
                printf("You guessed it!\n");
                correct++;
                cards[i].exposed = 1;
            }
        }

        if (correct == MAX_CARDS / 2) {
            printf("Congratulations, you win!\n");
            break;
        }
    }

    return 0;
}