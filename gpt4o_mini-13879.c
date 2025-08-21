//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *name;
    int cards[5];
    int cardCount;
} Player;

void shuffle(int *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        deck[i] = i;
    }
    srand(time(NULL));
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(int *deck, Player *player) {
    player->cardCount = 0;
    for (int i = 0; i < 5; i++) {
        player->cards[i] = deck[i + (player->name[0] == 'A' ? 0 : 5)];
        player->cardCount++;
    }
}

void displayCards(Player *player) {
    printf("%s's cards: ", player->name);
    for (int i = 0; i < player->cardCount; i++) {
        int rankIndex = player->cards[i] % 13;
        int suitIndex = player->cards[i] / 13;
        printf("%s of %s, ", ranks[rankIndex], suits[suitIndex]);
    }
    printf("\n");
}

int evaluateHand(Player *player) {
    // For simplicity, let's return the sum of ranks as the hand's strength
    int total = 0;
    for (int i = 0; i < player->cardCount; i++) {
        total += player->cards[i] % 13; // Just summing the ranks
    }
    return total;
}

void romanticMessage(Player *player1, Player *player2) {
    printf("\n--- A Romantic Poker Encounter ---\n");
    printf("%s smiles at %s, whispering sweet nothings between the bets...\n", player1->name, player2->name);
    printf("%s says: 'The stakes may be high, but my heart is all in for you.'\n", player1->name);
    printf("%s replies: 'With every card I hold, I wish for a winning hand that leads to your heart.'\n", player2->name);
}

int main() {
    int deck[MAX_CARDS];
    Player player1 = {"Alice", {0}, 0};
    Player player2 = {"Bob", {0}, 0};

    shuffle(deck);
    dealCards(deck, &player1);
    dealCards(deck, &player2);
    
    displayCards(&player1);
    displayCards(&player2);

    romanticMessage(&player1, &player2);

    int score1 = evaluateHand(&player1);
    int score2 = evaluateHand(&player2);

    if (score1 > score2) {
        printf("%s wins this round, but love is the true victor!\n", player1.name);
    } else if (score2 > score1) {
        printf("%s wins this round, but love is the true victor!\n", player2.name);
    } else {
        printf("It's a tie, just like our hearts - perfectly matched!\n");
    }

    printf("With the moon shining brightly, they decide to keep playing, hearts fluttering in the air...\n");

    return 0;
}