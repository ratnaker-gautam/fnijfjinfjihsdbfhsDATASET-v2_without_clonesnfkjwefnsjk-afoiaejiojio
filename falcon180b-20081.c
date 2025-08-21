//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char suit;
    int value;
} Card;

void initDeck(Card deck[]) {
    int i;
    for(i=0;i<52;i++) {
        deck[i].suit = 'A';
        deck[i].value = i+1;
    }
}

void shuffleDeck(Card deck[]) {
    int i,j;
    srand(time(NULL));
    for(i=0;i<52;i++) {
        j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(Card deck[], Card hand[], int numCards) {
    int i;
    for(i=0;i<numCards;i++) {
        hand[i] = deck[i];
    }
}

int getHandValue(Card hand[]) {
    int value = 0;
    int numAces = 0;
    int numFaceCards = 0;
    int straight = 0;
    int flush = 0;
    int numCards = 0;
    int i;

    for(i=0;i<5;i++) {
        if(hand[i].value == 1 || hand[i].value == 11 || hand[i].value == 12 || hand[i].value == 13) {
            numFaceCards++;
        } else if(hand[i].value == 14) {
            numAces++;
        }
        value += hand[i].value;
        numCards++;
    }

    if(numAces > 0 && numFaceCards == 0) {
        value = 21;
    }

    if(numFaceCards == 5) {
        value = 21;
    }

    if(straight) {
        value = 21;
    }

    if(flush) {
        value += 5;
    }

    return value;
}

int main() {
    Card deck[52];
    Card hand[5];
    int i,j,playerWins = 0,computerWins = 0,ties = 0;

    initDeck(deck);
    shuffleDeck(deck);

    while(1) {
        dealCard(deck,hand,5);
        dealCard(deck,hand+5,5);

        int playerValue = getHandValue(hand);
        int computerValue = getHandValue(hand+5);

        if(playerValue > 21) {
            printf("Bust! You lose.\n");
            computerWins++;
        } else if(computerValue > 21) {
            printf("Dealer busts! You win.\n");
            playerWins++;
        } else if(playerValue > computerValue) {
            printf("You win!\n");
            playerWins++;
        } else if(computerValue > playerValue) {
            printf("You lose.\n");
            computerWins++;
        } else {
            printf("It's a tie.\n");
            ties++;
        }

        if(playerWins >= 10 || computerWins >= 10 || ties >= 10) {
            break;
        }
    }

    return 0;
}