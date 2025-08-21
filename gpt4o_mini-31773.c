//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define NUM_CARDS 16
#define MAX_NAME_LEN 100

typedef struct {
    char value;  // the value of the card
    int revealed;  // 0 if hidden, 1 if revealed
} Card;

void initializeDeck(Card *deck) {
    char values[NUM_CARDS / 2] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (int i = 0; i < NUM_CARDS / 2; i++) {
        deck[i*2].value = values[i];
        deck[i*2 + 1].value = values[i];
        deck[i*2].revealed = 0;
        deck[i*2 + 1].revealed = 0;
    }
    // Shuffle the deck
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void printDeck(Card *deck) {
    printf("Current State of the Deck:\n");
    for (int i = 0; i < NUM_CARDS; i++) {
        if (deck[i].revealed) {
            printf("[%c] ", deck[i].value);
        } else {
            printf("[ ] ");
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int pickCard(Card *deck, int index) {
    if (index < 0 || index >= NUM_CARDS || deck[index].revealed) {
        printf("Invalid pick. Try again.\n");
        return -1;
    }
    deck[index].revealed = 1;
    return deck[index].value;
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    char playerName[MAX_NAME_LEN];
    int firstPick = -1, secondPick = -1;
    
    printf("Welcome to the C Memory Game!\n");
    printf("Enter your name: ");
    fgets(playerName, MAX_NAME_LEN, stdin);
    playerName[strcspn(playerName, "\n")] = 0; // Remove trailing newline

    initializeDeck(deck);
    
    int matchesFound = 0;
    while (matchesFound < NUM_CARDS / 2) {
        printDeck(deck);
        printf("%s, pick the first card (0-15): ", playerName);
        scanf("%d", &firstPick);
        char firstValue = pickCard(deck, firstPick);
        
        printDeck(deck);
        printf("%s, pick the second card (0-15): ", playerName);
        scanf("%d", &secondPick);
        char secondValue = pickCard(deck, secondPick);

        if (firstValue != -1 && secondValue != -1 && firstValue == secondValue) {
            printf("It's a match: [%c] and [%c]!\n", firstValue, secondValue);
            matchesFound++;
        } else {
            printf("Not a match. Try again!\n");
            if (firstValue != -1) {
                deck[firstPick].revealed = 0; // Hide the first pick again
            }
            if (secondValue != -1) {
                deck[secondPick].revealed = 0; // Hide the second pick again
            }
        }
        printf("Matches found: %d\n\n", matchesFound);
    }

    printf("Congratulations, %s! You have found all matches!\n", playerName);
    return 0;
}