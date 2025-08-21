//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    int value; // 2-14, where 11=J, 12=Q, 13=K, 14=A
    int suit;  // 0=Hearts, 1=Diamonds, 2=Clubs, 3=Spades
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    char name[20];
    int chipCount;
    int bet;
} Player;

Card deck[DECK_SIZE];
Player players[MAX_PLAYERS];
int playerCount = 0;

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++)
        for (int value = 2; value <= 14; value++)
            deck[index++] = (Card){value, suit};
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void addPlayer(char *name, int chips) {
    if (playerCount < MAX_PLAYERS) {
        strcpy(players[playerCount].name, name);
        players[playerCount].chipCount = chips;
        players[playerCount].bet = 0;
        playerCount++;
    }
}

void dealHands() {
    for (int i = 0; i < playerCount; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printCard(Card card) {
    const char *values[] = {"", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", values[card.value], suits[card.suit]);
}

void printPlayerHands() {
    for (int i = 0; i < playerCount; i++) {
        printf("%s's hand:\n", players[i].name);
        for (int j = 0; j < HAND_SIZE; j++) {
            printCard(players[i].hand[j]);
        }
    }
}

void bettingRound() {
    for (int i = 0; i < playerCount; i++) {
        printf("%s, you have %d chips. Enter bet (or type 0 to fold): ", players[i].name, players[i].chipCount);
        int bet;
        scanf("%d", &bet);
        if (bet > players[i].chipCount) {
            printf("You can't bet more than you have. Bet set to available chips.\n");
            bet = players[i].chipCount;
        }
        players[i].bet = bet;
        players[i].chipCount -= bet;
    }
}

void declareWinner() {
    // Simplified winner declaration: declare the first player as winner
    printf("The winner is: %s with the bet of %d chips!\n", players[0].name, players[0].bet);
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    // Adding players
    addPlayer("Alice", 100);
    addPlayer("Bob", 100);
    addPlayer("Charlie", 100);
    addPlayer("Diana", 100);
    
    dealHands();
    printPlayerHands();

    bettingRound();
    declareWinner();
    
    return 0;
}