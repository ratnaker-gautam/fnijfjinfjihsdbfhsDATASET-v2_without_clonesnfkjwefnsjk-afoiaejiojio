//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_CARDS 52
#define MAX_ROUNDS 10

typedef struct {
    int value;
    char suit;
} Card;

Card deck[TOTAL_CARDS];
int currentCardIndex = 0;
int score = 0;

void initializeDeck() {
    char suits[] = {'H', 'D', 'C', 'S'};
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 1; j <= 13; j++) {
            deck[index].value = j;
            deck[index].suit = suits[i];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int randIndex = rand() % TOTAL_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

Card drawCard() {
    if (currentCardIndex < TOTAL_CARDS) {
        return deck[currentCardIndex++];
    }
    Card invalidCard = {0, ' '};
    return invalidCard; // Return an invalid card when the deck is empty
}

void displayCard(Card card) {
    if (card.value == 0) {
        printf("No more cards to draw.\n");
        return;
    }
    const char *values[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    printf("Current Card: %s of %c\n", values[card.value], card.suit);
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Card currentCard = drawCard();
    displayCard(currentCard);

    for (int round = 1; round <= MAX_ROUNDS; round++) {
        printf("Round %d: Will the next card be higher (H) or lower (L)? ", round);
        char choice;
        scanf(" %c", &choice);
        
        Card nextCard = drawCard();
        displayCard(nextCard);

        if (nextCard.value == 0) {
            printf("No more cards to draw. Ending game.\n");
            break;
        }

        if ((choice == 'H' && nextCard.value > currentCard.value) || 
            (choice == 'L' && nextCard.value < currentCard.value)) {
            printf("Correct! You gain a point.\n");
            score++;
        } else {
            printf("Incorrect! You lose this round.\n");
            break;
        }

        currentCard = nextCard;  // set next drawn card as current
    }

    printf("Game Over! Your total score: %d\n", score);
    return 0;
}