//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int balance;
} Player;

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            deck[index].rank = (char *)ranks[rank];
            deck[index].suit = (char *)suits[suit];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].balance = 100; // Starting balance for each player
    }
}

void displayHand(Player *player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s, ", player->hand[i].rank, player->hand[i].suit);
    }
    printf("Balance: $%d\n", player->balance);
}

int playerBet(int playerIndex) {
    int bet;
    printf("Player %d, you have $%d. Enter your bet: ", playerIndex + 1, players[playerIndex].balance);
    scanf("%d", &bet);
    
    if (bet <= 0 || bet > players[playerIndex].balance) {
        printf("Invalid bet amount! Try again.\n");
        return playerBet(playerIndex);
    }
    players[playerIndex].balance -= bet;
    return bet;
}

void playRound() {
    int bets[NUM_PLAYERS] = {0};
    
    printf("Dealing cards...\n");
    dealHands();
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        displayHand(&players[i]);
        bets[i] = playerBet(i);
    }
    
    // Determine the winner based on highest card (simplified for this example)
    int winner = 0; // Assume player 1 is winner for simplicity (could add logic here)
    printf("Player %d wins with a pot of $%d!\n", winner + 1, bets[0] + bets[1]);
}

int main() {
    initializeDeck();
    shuffleDeck();
    
    char continuePlaying = 'y';
    while (continuePlaying == 'y') {
        playRound();
        printf("Do you want to play another round? (y/n): ");
        scanf(" %c", &continuePlaying);
    }
    
    printf("Thank you for playing Poker!\n");
    return 0;
}