//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define SIZE 4
#define TOTAL_CARDS (SIZE * SIZE)
#define HIDDEN_CHAR '*'

typedef struct {
    char value;
    int revealed;
} Card;

void initializeDeck(Card deck[]) {
    char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (int i = 0; i < TOTAL_CARDS; i++) {
        deck[i].value = symbols[i / 2];
        deck[i].revealed = 0;
    }
}

void shuffleDeck(Card deck[]) {
    srand(time(NULL));
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void displayDeck(Card deck[]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (deck[i * SIZE + j].revealed) {
                printf(" %c ", deck[i * SIZE + j].value);
            } else {
                printf(" %c ", HIDDEN_CHAR);
            }
        }
        printf("\n");
    }
}

int isGameWon(Card deck[]) {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        if (!deck[i].revealed) {
            return 0;
        }
    }
    return 1;
}

void playGame() {
    Card deck[TOTAL_CARDS];
    initializeDeck(deck);
    shuffleDeck(deck);

    int firstGuess, secondGuess;
    while (!isGameWon(deck)) {
        displayDeck(deck);
        printf("Enter the position of the first card (1-16): ");
        scanf("%d", &firstGuess);
        firstGuess--; // convert to zero-based index

        printf("Enter the position of the second card (1-16): ");
        scanf("%d", &secondGuess);
        secondGuess--; // convert to zero-based index

        if (firstGuess < 0 || firstGuess >= TOTAL_CARDS || secondGuess < 0 || secondGuess >= TOTAL_CARDS ||
            firstGuess == secondGuess || deck[firstGuess].revealed || deck[secondGuess].revealed) {
            printf("Invalid input, try again.\n");
            continue;
        }

        deck[firstGuess].revealed = 1;
        deck[secondGuess].revealed = 1;

        displayDeck(deck);
        if (deck[firstGuess].value != deck[secondGuess].value) {
            printf("Not a match!\n");
            sleep(2); // Wait before hiding cards again
            deck[firstGuess].revealed = 0;
            deck[secondGuess].revealed = 0;
        } else {
            printf("It's a match!\n");
        }
    }

    printf("Congratulations! You've found all pairs!\n");
}

int main() {
    printf("Welcome to the Memory Game!\n");
    playGame();
    return 0;
}