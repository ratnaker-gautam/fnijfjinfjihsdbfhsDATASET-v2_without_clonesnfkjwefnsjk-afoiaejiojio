//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a card
void printCard(int card) {
    if (card < 10) {
        printf("%d of ", card);
    } else if (card == 10) {
        printf("Jack of ");
    } else if (card == 11) {
        printf("Queen of ");
    } else if (card == 12) {
        printf("King of ");
    } else {
        printf("Ace of ");
    }
    
    switch (card) {
        case 0:
            printf("Spades");
            break;
        case 1:
            printf("Clubs");
            break;
        case 2:
            printf("Hearts");
            break;
        case 3:
            printf("Diamonds");
            break;
        default:
            printf("Invalid card");
    }
    
    printf("\n");
}

// Function to deal a card to a player
void dealCard(int player, int deck[]) {
    int card = deck[player];
    printf("Player %d draws %d\n", player, card);
    printCard(card);
    deck[player] = 0; // Remove card from deck
}

// Function to play a hand
void playHand(int player, int deck[], int bet) {
    int numCards = 0;
    int handValue = 0;
    
    for (int i = 0; i < 5; i++) {
        dealCard(player, deck);
        numCards++;
    }
    
    if (numCards == 5) {
        printf("Player %d has a straight flush!\n", player);
        handValue += 5000;
    } else if (numCards == 4) {
        printf("Player %d has four of a kind!\n", player);
        handValue += 2500;
    } else if (numCards == 3) {
        printf("Player %d has a full house!\n", player);
        handValue += 1000;
    } else if (numCards == 2) {
        printf("Player %d has a pair!\n", player);
        handValue += 500;
    } else {
        printf("Player %d has a high card!\n", player);
    }
    
    printf("Player %d's hand value is %d\n", player, handValue);
    printf("Player %d has %d cards in hand\n", player, numCards);
}

// Function to play a game
void playGame(int player1, int player2) {
    int deck[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
    int player1Cards[5];
    int player2Cards[5];
    int bet = 100;
    int numPlayers = 2;
    
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < 5; j++) {
            player1Cards[j] = 0;
            player2Cards[j] = 0;
        }
    }
    
    printf("Welcome to C Poker!\n");
    printf("Player 1: %s\n", "Player 1");
    printf("Player 2: %s\n", "Player 2");
    printf("Bet: %d\n", bet);
    
    while (bet > 0) {
        printf("Player 1, do you want to play? (y/n)\n");
        char p1Play = getchar();
        if (p1Play == 'y' || p1Play == 'Y') {
            playHand(1, deck, bet);
            if (bet > 0) {
                printf("Player 2, do you want to play? (y/n)\n");
                char p2Play = getchar();
                if (p2Play == 'y' || p2Play == 'Y') {
                    playHand(2, deck, bet);
                }
            }
        }
        printf("Player 1's chips: %d\n", bet);
        printf("Player 2's chips: %d\n", bet);
        if (bet <= 0) {
            printf("Player 1 wins!\n");
            break;
        }
        if (bet > 0) {
            printf("Player 2 wins!\n");
            break;
        }
    }
    
    printf("Player 1: %s\n", "Player 1");
    printf("Player 2: %s\n", "Player 2");
    printf("Bet: %d\n", bet);
}

int main() {
    playGame(1, 2);
    return 0;
}