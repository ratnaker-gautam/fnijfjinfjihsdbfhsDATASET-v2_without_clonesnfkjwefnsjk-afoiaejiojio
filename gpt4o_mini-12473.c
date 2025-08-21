//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_HAND 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[CARDS_PER_HAND];
} Player;

void initialize_deck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            strcpy(deck[index].rank, ranks[rank]);
            strcpy(deck[index].suit, suits[suit]);
            index++;
        }
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(Card deck[], Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_PER_HAND + j];
        }
    }
}

void print_hand(Player player, const char *name) {
    printf("%s's Hand:\n", name);
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

int hand_value(Player player) {
    int value = 0;
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        if (strcmp(player.hand[i].rank, "A") == 0) {
            value += 14;
        } else if (strcmp(player.hand[i].rank, "K") == 0) {
            value += 13;
        } else if (strcmp(player.hand[i].rank, "Q") == 0) {
            value += 12;
        } else if (strcmp(player.hand[i].rank, "J") == 0) {
            value += 11;
        } else {
            value += atoi(player.hand[i].rank);
        }
    }
    return value;
}

void determine_winner(Player players[]) {
    int player_value = hand_value(players[0]);
    int dealer_value = hand_value(players[1]);

    printf("\nTotal hand values:\n");
    printf("Player: %d\n", player_value);
    printf("Dealer: %d\n", dealer_value);

    if (player_value > dealer_value) {
        printf("Player wins!\n");
    } else if (dealer_value > player_value) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    initialize_deck(deck);
    shuffle_deck(deck);
    
    deal_cards(deck, players);
    
    print_hand(players[0], "Player");
    print_hand(players[1], "Dealer");

    determine_winner(players);

    return 0;
}