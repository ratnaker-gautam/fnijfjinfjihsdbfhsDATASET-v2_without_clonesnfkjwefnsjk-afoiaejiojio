//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS (ROWS * COLS)
#define CARDS_IN_ROW 4

typedef struct {
    char symbol;
    int revealed;
} Card;

void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void printBoard(Card deck[], int revealed[]);
void chooseCards(Card deck[], int revealed[], int *first, int *second);
int checkMatch(Card deck[], int first, int second);
int gameWon(int revealed[]);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeDeck(Card deck[]) {
    char symbols[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; i < TOTAL_CARDS / 2; i++) {
        deck[i * 2].symbol = symbols[i]; // Assign symbol for pair
        deck[i * 2 + 1].symbol = symbols[i]; // Assign same symbol to create a pair
        deck[i * 2].revealed = 0; // Mark as not revealed
        deck[i * 2 + 1].revealed = 0; // Mark as not revealed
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

void printBoard(Card deck[], int revealed[]) {
    printf("Memory Game Board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int index = i * COLS + j;
            if (revealed[index]) {
                printf(" %c ", deck[index].symbol);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void chooseCards(Card deck[], int revealed[], int *first, int *second) {
    printf("Choose first card (0-15): ");
    scanf("%d", first);
    revealed[*first] = 1; // Reveal first card
    printBoard(deck, revealed);

    printf("Choose second card (0-15): ");
    scanf("%d", second);
    revealed[*second] = 1; // Reveal second card
    printBoard(deck, revealed);
}

int checkMatch(Card deck[], int first, int second) {
    return deck[first].symbol == deck[second].symbol;
}

int gameWon(int revealed[]) {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        if (!revealed[i]) {
            return 0; // If there's at least one card not revealed
        }
    }
    return 1; // All cards revealed
}

void playGame() {
    Card deck[TOTAL_CARDS];
    int revealed[TOTAL_CARDS] = {0};
    int first, second;

    initializeDeck(deck);
    shuffleDeck(deck);

    while (!gameWon(revealed)) {
        printBoard(deck, revealed);
        chooseCards(deck, revealed, &first, &second);

        if (checkMatch(deck, first, second)) {
            printf("It's a match!\n\n");
        } else {
            printf("Not a match! Try again.\n");
            revealed[first] = 0; // Hide first card
            revealed[second] = 0; // Hide second card
        }
    }

    printf("Congratulations! You've matched all the cards!\n");
}