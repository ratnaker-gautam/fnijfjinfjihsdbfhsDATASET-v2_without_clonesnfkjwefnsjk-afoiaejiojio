//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define TOTAL_CARDS (SIZE * SIZE)
#define CARD_SIZE 2
#define MAX_TRIES 5

typedef struct {
    char value[CARD_SIZE];
    int revealed;
} Card;

void initializeDeck(Card deck[TOTAL_CARDS]) {
    char *symbols = "ABCDEFGH";
    int index = 0;

    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        snprintf(deck[index].value, CARD_SIZE, "%c", symbols[i]);
        deck[index].revealed = 0;
        index++;
        snprintf(deck[index].value, CARD_SIZE, "%c", symbols[i]);
        deck[index].revealed = 0;
        index++;
    }

    // Shuffle the deck
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void displayBoard(Card deck[TOTAL_CARDS]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int index = i * SIZE + j;
            if (deck[index].revealed) {
                printf("%s ", deck[index].value);
            } else {
                printf("?? ");
            }
        }
        printf("\n");
    }
}

int checkMatch(Card deck[TOTAL_CARDS], int first, int second) {
    return strcmp(deck[first].value, deck[second].value) == 0;
}

void playGame() {
    Card deck[TOTAL_CARDS];
    int foundPairs = 0;
    int tries = MAX_TRIES;
    int firstChoice, secondChoice;

    initializeDeck(deck);

    printf("Welcome to the Memory Game!\n");
    
    while (foundPairs < TOTAL_CARDS / 2 && tries > 0) {
        displayBoard(deck);

        printf("You have %d tries left. Choose two cards by entering their positions (0-15):\n", tries);
        printf("First choice: ");
        scanf("%d", &firstChoice);
        
        if (firstChoice < 0 || firstChoice >= TOTAL_CARDS || deck[firstChoice].revealed) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        
        deck[firstChoice].revealed = 1;
        displayBoard(deck);
        
        printf("Second choice: ");
        scanf("%d", &secondChoice);
        
        if (secondChoice < 0 || secondChoice >= TOTAL_CARDS || secondChoice == firstChoice || deck[secondChoice].revealed) {
            printf("Invalid choice. Try again.\n");
            deck[firstChoice].revealed = 0; // Hide the first selected card
            continue;
        }

        deck[secondChoice].revealed = 1;
        displayBoard(deck);

        if (checkMatch(deck, firstChoice, secondChoice)) {
            printf("It's a match!\n");
            foundPairs++;
        } else {
            printf("No match! Try again.\n");
            tries--;
            deck[firstChoice].revealed = 0; // Hide the first selected card
            deck[secondChoice].revealed = 0; // Hide the second selected card
        }
    }

    if (foundPairs == TOTAL_CARDS / 2) {
        printf("Congratulations! You found all pairs!\n");
    } else {
        printf("Game over! You ran out of tries.\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    playGame();
    return 0;
}