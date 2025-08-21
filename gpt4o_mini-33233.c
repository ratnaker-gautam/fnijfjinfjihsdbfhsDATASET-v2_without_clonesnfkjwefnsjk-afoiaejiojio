//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_CARDS 16
#define MAX_TRIES 10

typedef struct {
    char value;
    int revealed;
} Card;

void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void printDeck(Card deck[], int reveal_index1, int reveal_index2);
int getCardIndex();
int checkMatch(Card deck[], int index1, int index2);
void playGame();

int main() {
    printf("Welcome to the Memory Game!\n");
    playGame();
    return 0;
}

void initializeDeck(Card deck[]) {
    char values[] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D',
                     'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'};
    for (int i = 0; i < MAX_CARDS; i++) {
        deck[i].value = values[i];
        deck[i].revealed = 0;
    }
}

void shuffleDeck(Card deck[]) {
    srand(time(NULL));
    for (int i = MAX_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void printDeck(Card deck[], int reveal_index1, int reveal_index2) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < MAX_CARDS; i++) {
        if (deck[i].revealed || i == reveal_index1 || i == reveal_index2) {
            printf(" [%c] ", deck[i].value);
        } else {
            printf(" [ ] ");
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
}

int getCardIndex() {
    int index;
    printf("Enter the card position (0-15): ");
    scanf("%d", &index);
    return index >= 0 && index < MAX_CARDS ? index : -1;
}

int checkMatch(Card deck[], int index1, int index2) {
    return deck[index1].value == deck[index2].value;
}

void playGame() {
    Card deck[MAX_CARDS];
    initializeDeck(deck);
    shuffleDeck(deck);
    
    int matches_found = 0;
    for (int tries = 0; tries < MAX_TRIES && matches_found < MAX_CARDS / 2; tries++) {
        printDeck(deck, -1, -1);
        
        int index1 = getCardIndex();
        if (index1 == -1 || deck[index1].revealed) {
            printf("Invalid selection. Try again!\n");
            tries--;
            continue;
        }
        
        int index2 = getCardIndex();
        if (index2 == -1 || deck[index2].revealed || index1 == index2) {
            printf("Invalid selection. Try again!\n");
            tries--;
            continue;
        }
        
        printDeck(deck, index1, index2);
        sleep(2); // Pause to allow player to see selected cards
        
        if (checkMatch(deck, index1, index2)) {
            printf("It's a match!\n");
            deck[index1].revealed = 1;
            deck[index2].revealed = 1;
            matches_found++;
        } else {
            printf("No match! Try again.\n");
        }
    }
    
    if (matches_found == MAX_CARDS / 2) {
        printf("Congratulations! You've found all matches!\n");
    } else {
        printf("Game over! You've used all attempts.\n");
    }
}