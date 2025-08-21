//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // Defines the grid size as 4x4
#define TOTAL_CARDS (SIZE * SIZE)
#define MAX_TRIES 20

typedef struct {
    int value;
    bool isFlipped;
} Card;

// Function prototypes
void initializeCards(Card cards[]);
void shuffleCards(Card cards[]);
void printBoard(Card cards[]);
bool flipCard(Card cards[], int index);
void revealBoard(Card cards[]);

int main() {
    Card cards[TOTAL_CARDS];
    initializeCards(cards);
    shuffleCards(cards);

    int tries = 0;
    int firstCard = -1, secondCard = -1;
    int pairsFound = 0;

    while (pairsFound < (TOTAL_CARDS / 2) && tries < MAX_TRIES) {
        printBoard(cards);
        printf("Try %d / %d\n", tries + 1, MAX_TRIES);
        printf("Enter the index of the first card to flip (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &firstCard);
        if (firstCard < 0 || firstCard >= TOTAL_CARDS || cards[firstCard].isFlipped) {
            printf("Invalid choice!\n");
            continue;
        }

        if (!flipCard(cards, firstCard)) {
            continue;
        }
        printBoard(cards);

        printf("Enter the index of the second card to flip (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &secondCard);
        if (secondCard < 0 || secondCard >= TOTAL_CARDS || cards[secondCard].isFlipped || secondCard == firstCard) {
            printf("Invalid choice!\n");
            cards[firstCard].isFlipped = false;  // Unflip the first card
            continue;
        }

        flipCard(cards, secondCard);
        printBoard(cards);
        tries++;

        if (cards[firstCard].value == cards[secondCard].value) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match! Try again.\n");
            cards[firstCard].isFlipped = false;
            cards[secondCard].isFlipped = false;
        }
    }

    revealBoard(cards);
    if (pairsFound == (TOTAL_CARDS / 2)) {
        printf("Congratulations! You've found all pairs!\n");
    } else {
        printf("Game over! Better luck next time!\n");
    }

    return 0;
}

void initializeCards(Card cards[]) {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        cards[i].value = i / 2;  // Each value appears twice
        cards[i].isFlipped = false;
    }
}

void shuffleCards(Card cards[]) {
    srand(time(NULL));
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void printBoard(Card cards[]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            if (cards[index].isFlipped) {
                printf("%d\t", cards[index].value);
            } else {
                printf("X\t");
            }
        }
        printf("\n");
    }
}

bool flipCard(Card cards[], int index) {
    if (index < 0 || index >= TOTAL_CARDS) return false;
    if (!cards[index].isFlipped) {
        cards[index].isFlipped = true;
        return true;
    }
    return false;
}

void revealBoard(Card cards[]) {
    printf("Final Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            printf("%d\t", cards[index].value);
        }
        printf("\n");
    }
}