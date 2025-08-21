//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 16
#define GRID_SIZE 4

typedef struct {
    char value;
    int revealed; // 0 for hidden, 1 for revealed
} Card;

void initializeCards(Card cards[], int pairCount);
void shuffleCards(Card cards[], int size);
void displayGrid(Card cards[], int size);
int checkMatch(Card cards[], int firstIndex, int secondIndex);

int main() {
    Card cards[MAX_CARDS];
    int selectedCard1 = -1, selectedCard2 = -1;
    int pairsFound = 0;
    int totalPairs = MAX_CARDS / 2;
    char continuePlaying = 'y';

    srand(time(NULL));

    int pairCount = totalPairs; // Number of pairs (e.g. 8 pairs for 16 cards)
    initializeCards(cards, pairCount);
    shuffleCards(cards, MAX_CARDS);

    while (pairsFound < totalPairs) {
        displayGrid(cards, GRID_SIZE);
        printf("Select first card (0 to %d): ", MAX_CARDS - 1);
        scanf("%d", &selectedCard1);
        if (selectedCard1 < 0 || selectedCard1 >= MAX_CARDS || cards[selectedCard1].revealed) {
            printf("Invalid selection. Try again.\n");
            continue;
        }

        cards[selectedCard1].revealed = 1;
        displayGrid(cards, GRID_SIZE);

        printf("Select second card (0 to %d): ", MAX_CARDS - 1);
        scanf("%d", &selectedCard2);
        if (selectedCard2 < 0 || selectedCard2 >= MAX_CARDS || cards[selectedCard2].revealed || selectedCard2 == selectedCard1) {
            printf("Invalid selection. Try again.\n");
            cards[selectedCard1].revealed = 0; // Hide the first card again
            continue;
        }

        cards[selectedCard2].revealed = 1;
        displayGrid(cards, GRID_SIZE);

        if (checkMatch(cards, selectedCard1, selectedCard2)) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match!\n");
            // Hide the cards again after a moment
            printf("Hiding cards...\n");
            cards[selectedCard1].revealed = 0;
            cards[selectedCard2].revealed = 0;
        }

        if (pairsFound < totalPairs) {
            printf("Continue playing? (y/n): ");
            scanf(" %c", &continuePlaying);
            if (continuePlaying != 'y') {
                break;
            }
        }
    }

    if (pairsFound == totalPairs) {
        printf("Congratulations! You've found all the pairs!\n");
    }

    return 0;
}

void initializeCards(Card cards[], int pairCount) {
    for (int i = 0; i < pairCount; i++) {
        cards[i * 2].value = 'A' + i; // Assigning letters A to H for pairs
        cards[i * 2 + 1].value = 'A' + i;
        cards[i * 2].revealed = 0;
        cards[i * 2 + 1].revealed = 0;
    }
}

void shuffleCards(Card cards[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void displayGrid(Card cards[], int size) {
    printf("\nCurrent Card State:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int index = i * size + j;
            if (cards[index].revealed) {
                printf(" %c ", cards[index].value);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

int checkMatch(Card cards[], int firstIndex, int secondIndex) {
    return cards[firstIndex].value == cards[secondIndex].value;
}