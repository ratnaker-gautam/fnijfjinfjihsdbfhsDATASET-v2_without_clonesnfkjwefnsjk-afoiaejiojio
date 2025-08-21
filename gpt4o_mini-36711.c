//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

typedef struct {
    char suit;
    char rank;
} Card;

Card deck[DECK_SIZE];
Card playerHands[PLAYER_COUNT][HAND_SIZE];

void initializeDeck() {
    char suits[] = {'H', 'D', 'C', 'S'};
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    int index = 0;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            playerHands[i][j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", hand[i].rank, hand[i].suit);
    }
    printf("\n");
}

void printStatistics(int wins[], int rounds) {
    printf("Game Statistics:\n");
    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("Player %d wins: %d\n", i + 1, wins[i]);
    }
    printf("Total rounds played: %d\n", rounds);
}

int evaluateHand(Card hand[]) {
    int rankCount[13] = {0};
    int suitCount[4] = {0};
    
    for (int i = 0; i < HAND_SIZE; i++) {
        // Calculate rank index
        char rank = hand[i].rank;
        int rankIndex = (rank >= '2' && rank <= '9') ? rank - '2' :
                        (rank == 'T') ? 8 : 
                        (rank == 'J') ? 9 : 
                        (rank == 'Q') ? 10 : 
                        (rank == 'K') ? 11 : 
                        12;

        rankCount[rankIndex]++;
        
        // Count suits
        switch (hand[i].suit) {
            case 'H': suitCount[0]++; break;
            case 'D': suitCount[1]++; break;
            case 'C': suitCount[2]++; break;
            case 'S': suitCount[3]++; break;
        }
    }

    // Simple evaluation: highest pair wins
    for (int i = 12; i >= 0; i--) { // Checking for pairs
        if (rankCount[i] > 1) {
            return i; // Return index of the pair
        }
    }

    return -1; // No pairs found
}

int main() {
    initializeDeck();
    shuffleDeck();
    dealCards();

    int wins[PLAYER_COUNT] = {0};
    int rounds = 10; // Number of rounds to simulate

    for (int r = 0; r < rounds; r++) {
        int playerScores[PLAYER_COUNT];
        
        for (int i = 0; i < PLAYER_COUNT; i++) {
            playerScores[i] = evaluateHand(playerHands[i]);
        }

        // Determine winner
        int winnerIndex = -1;
        for (int i = 0; i < PLAYER_COUNT; i++) {
            if (winnerIndex == -1 || playerScores[i] > playerScores[winnerIndex]) {
                winnerIndex = i;
            }
        }

        if (winnerIndex != -1) {
            wins[winnerIndex]++;
        }

        // Prepare for the next round
        shuffleDeck();
        dealCards();
    }

    printStatistics(wins, rounds);
    return 0;
}