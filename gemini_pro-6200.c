//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: inquisitive
// Embark on an Enchanting Poker Adventure!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the intriguing suits and ranks of our captivating deck
char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
char* ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

// Let's create our captivating deck of 52 cards
typedef struct card {
    char* suit;
    char* rank;
} Card;

Card deck[52];

// Initialize our deck with its captivating cards
void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

// Let's shuffle our deck, adding elements of surprise
void shuffleDeck() {
    for (int i = 0; i < 52; i++) {
        // Select a random card index
        int j = rand() % 52;
        // Perform the captivating card swap
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Reveal the enchanting cards to the curious onlooker
void printCard(Card card) {
    printf("%s of %s\n", card.rank, card.suit);
}

// Commence the captivating game of Poker!
int main() {
    // Initialize and shuffle our enthralling deck
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    // Distribute the first two captivating cards to each player
    Card player1_cards[2];
    Card player2_cards[2];
    for (int i = 0; i < 2; i++) {
        player1_cards[i] = deck[i];
        player2_cards[i] = deck[i + 2];
    }

    // Display the enchanting cards held by each player
    printf("Player 1's Cards:\n");
    for (int i = 0; i < 2; i++) {
        printCard(player1_cards[i]);
    }

    printf("\nPlayer 2's Cards:\n");
    for (int i = 0; i < 2; i++) {
        printCard(player2_cards[i]);
    }

    // Let the game of chance and strategy unfold
    printf("\nLet the Enchanting Poker Battle Commence!\n");
    return 0;
}