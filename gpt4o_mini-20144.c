//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Structure of a Card
typedef struct {
    char* suit;
    char* rank;
} Card;

// Declaration of Functions
void initializeDeck(Card* deck);
void shuffleDeck(Card* deck);
void dealHands(Card* deck, Card* player1, Card* player2);
void displayHand(Card* hand, const char* playerName);
int compareHands(Card* hand1, Card* hand2);
void announceResult(int result);

int main() {
    // The Deck, Players' Hands
    Card deck[DECK_SIZE], player1[HAND_SIZE], player2[HAND_SIZE];
    
    // The Deck is filled with cards befitting a dreamers' tale
    initializeDeck(deck);
    // Shuffle the Cards, as fate doth twist and turn
    shuffleDeck(deck);
    
    // Dealing the hands, as fortune may decree
    dealHands(deck, player1, player2);
    
    // Presenting the hands, joyful or forlorn
    displayHand(player1, "Romeo");
    displayHand(player2, "Juliet");
    
    // Comparing hands, let the trumpets sound
    int result = compareHands(player1, player2);
    
    // The verdict thus declared
    announceResult(result);
    
    return 0;
}

void initializeDeck(Card* deck) {
    const char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char* ranks[] = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10",
        "Jack", "Queen", "King", "Ace"
    };

    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char*)suits[i];
            deck[index].rank = (char*)ranks[j];
            index++;
        }
    }
}

void shuffleDeck(Card* deck) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands(Card* deck, Card* player1, Card* player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1[i] = deck[i];
        player2[i] = deck[HAND_SIZE + i];
    }
}

void displayHand(Card* hand, const char* playerName) {
    printf("%s's hand:\n", playerName);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
    printf("\n");
}

int compareHands(Card* hand1, Card* hand2) {
    int sum1 = 0, sum2 = 0;
    
    for (int i = 0; i < HAND_SIZE; i++) {
        sum1 += (hand1[i].rank[0] >= '2' && hand1[i].rank[0] <= '9') ? hand1[i].rank[0] - '0' : 10;
        sum2 += (hand2[i].rank[0] >= '2' && hand2[i].rank[0] <= '9') ? hand2[i].rank[0] - '0' : 10;
    }
    
    return (sum1 > sum2) ? 1 : (sum1 < sum2) ? -1 : 0;
}

void announceResult(int result) {
    if (result == 1) {
        printf("Hark! Romeo claims victory!\n");
    } else if (result == -1) {
        printf("Alas! Juliet reigns supreme!\n");
    } else {
        printf("A draw, a tragic twist in our tale!\n");
    }
}