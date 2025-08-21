//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4
#define TOTAL_CARDS (SIZE * SIZE)

typedef struct {
    char symbol;
    bool exposed;
} Card;

Card deck[TOTAL_CARDS];

void initializeDeck() {
    char symbols[] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D', 'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'};
    for (int i = 0; i < TOTAL_CARDS; i++) {
        deck[i].symbol = symbols[i];
        deck[i].exposed = false;
    }

    // Shuffle the deck
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int r = rand() % TOTAL_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void displayDeck() {
    printf("Current Deck Status:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            if (deck[index].exposed) {
                printf("[%c] ", deck[index].symbol);
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

bool checkMatch(int first, int second) {
    return deck[first].symbol == deck[second].symbol;
}

void exposeCard(int index) {
    deck[index].exposed = true;
}

void hideCard(int index) {
    deck[index].exposed = false;
}

int main() {
    srand(time(NULL));
    initializeDeck();

    int moves = 0;
    int matches = 0;
    bool found = false;
    int firstCard, secondCard;

    while (matches < SIZE) {
        displayDeck();
        printf("Select the first card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &firstCard);
        exposeCard(firstCard);

        displayDeck();
        printf("Select the second card (0-%d): ", TOTAL_CARDS - 1);
        scanf("%d", &secondCard);
        exposeCard(secondCard);
        moves++;

        if (checkMatch(firstCard, secondCard)) {
            printf("It's a match!\n");
            matches++;
        } else {
            printf("Not a match! Try again.\n");
            hideCard(firstCard);
            hideCard(secondCard);
        }

        // Print statistical data
        printf("Total Moves: %d\n", moves);
        printf("Total Matches: %d\n", matches);
        printf("Success Rate: %.2f%%\n", (matches / (float)moves) * 100);

        if (matches == SIZE) {
            found = true;
            break;
        }
    }

    if (found) {
        printf("Congratulations! You've matched all cards!\n");
    }

    return 0;
}