//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

const char *suitNames[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rankNames[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

void initializeDeck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card deck[], Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1->hand[i] = deck[i];
        player2->hand[i] = deck[i + HAND_SIZE];
    }
}

void printHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", rankNames[player.hand[i].rank], suitNames[player.hand[i].suit]);
    }
}

int calculateScore(Player player) {
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        score += player.hand[i].rank;
    }
    return score;
}

void determineWinner(Player player1, Player player2) {
    if (player1.score > player2.score) {
        printf("Player 1 wins with a score of %d!\n", player1.score);
    } else if (player1.score < player2.score) {
        printf("Player 2 wins with a score of %d!\n", player2.score);
    } else {
        printf("It's a tie with both scoring %d!\n", player1.score);
    }
}

void playPoker() {
    Card deck[DECK_SIZE];
    Player player1, player2;

    srand(time(NULL));
    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, &player1, &player2);

    printf("Player 1's Hand:\n");
    printHand(player1);

    printf("\nPlayer 2's Hand:\n");
    printHand(player2);

    player1.score = calculateScore(player1);
    player2.score = calculateScore(player2);

    printf("\nCalculating Scores...\n");
    printf("Player 1 Score: %d\n", player1.score);
    printf("Player 2 Score: %d\n", player2.score);

    determineWinner(player1, player2);
}

int main() {
    char choice;
    printf("Welcome to the Poker Game!\n");
    do {
        playPoker();
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
    printf("Thank you for playing!\n");
    return 0;
}