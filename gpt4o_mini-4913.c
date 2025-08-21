//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 5
#define DECK_SIZE 52
#define SUITS 4
#define RANKS 13

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[MAX_CARDS];
    int numCards;
    int totalBet;
} Player;

const char *suitNames[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rankNames[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

Card deck[DECK_SIZE];
Player players[2];

// Function prototypes
void createDeck();
void shuffleDeck();
void dealCards();
void printHand(Player *player);
int evaluateHand(Player *player);
void playRound();
void announceWinner(int winner);
void clearScreen();

int main() {
    srand(time(NULL));
    createDeck();
    shuffleDeck();

    while (1) {
        playRound();
        char choice;
        printf("Do you want to play another round? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') break;
        clearScreen();
    }
    return 0;
}

void createDeck() {
    for (int rank = 0; rank < RANKS; rank++) {
        for (int suit = 0; suit < SUITS; suit++) {
            deck[rank * SUITS + suit].rank = rank;
            deck[rank * SUITS + suit].suit = suit;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < 2; i++) {
        players[i].numCards = 5;
        players[i].totalBet = 0;
        for (int j = 0; j < MAX_CARDS; j++) {
            players[i].hand[j] = deck[i * MAX_CARDS + j];
        }
    }
}

void printHand(Player *player) {
    printf("Hand: ");
    for (int i = 0; i < player->numCards; i++) {
        printf("%s of %s ", rankNames[player->hand[i].rank], suitNames[player->hand[i].suit]);
    }
    printf("\n");
}

int evaluateHand(Player *player) {
    // A simple hand evaluation (this could be improved)
    int score = 0;
    for (int i = 0; i < player->numCards; i++) {
        score += player->hand[i].rank + 2; // simple scoring: 2 for '2', ... 14 for 'A'
    }
    return score;
}

void playRound() {
    dealCards();
    
    for (int i = 0; i < 2; i++) {
        printHand(&players[i]);
        printf("Player %d, place your bet: ", i + 1);
        scanf("%d", &players[i].totalBet);
    }

    int player1Score = evaluateHand(&players[0]);
    int player2Score = evaluateHand(&players[1]);

    printf("Player 1's Score: %d\n", player1Score);
    printf("Player 2's Score: %d\n", player2Score);
    
    if (player1Score > player2Score) {
        announceWinner(0);
    } else if (player2Score > player1Score) {
        announceWinner(1);
    } else {
        printf("It's a tie! No winner this round.\n");
    }
}

void announceWinner(int winner) {
    printf("Player %d wins!\n", winner + 1);
}

void clearScreen() {
    printf("\033[H\033[J");
}