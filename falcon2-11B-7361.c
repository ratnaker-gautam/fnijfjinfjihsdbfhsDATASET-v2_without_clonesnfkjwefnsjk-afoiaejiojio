//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_CARDS 13
#define MAX_PLAYERS 10

// Card types
typedef enum {
    SPADE, HEART, DIAMOND, CLUB
} CardType;

// Card structure
typedef struct {
    CardType type;
    int value;
} Card;

// Player structure
typedef struct {
    char name[20];
    Card hand[MAX_CARDS];
    int score;
} Player;

// Global variables
Player players[MAX_PLAYERS];
int num_players;
int num_cards_drawn;

// Function to draw a card from the deck
void draw_card(Card *deck, Card *drawn) {
    *drawn = deck[num_cards_drawn];
    num_cards_drawn++;
    if (num_cards_drawn >= MAX_CARDS) {
        num_cards_drawn = 0;
        for (int i = 0; i < MAX_CARDS; i++) {
            shuffle(deck + i);
        }
    }
}

// Function to shuffle the deck
void shuffle(Card *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % (MAX_CARDS - i);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal cards to players
void deal_cards(Card *deck, int num_players) {
    for (int i = 0; i < num_players; i++) {
        Player *player = &players[i];
        player->score = 0;
        for (int j = 0; j < 5; j++) {
            draw_card(deck, &player->hand[j]);
            printf("%s drew %d of %s\n", player->name, player->hand[j].value,
                   player->hand[j].type == SPADE? "Spade" :
                   player->hand[j].type == HEART? "Heart" :
                   player->hand[j].type == DIAMOND? "Diamond" : "Club");
        }
    }
}

// Function to print player hands
void print_hands() {
    for (int i = 0; i < num_players; i++) {
        printf("Player %d's hand: ", i + 1);
        for (int j = 0; j < 5; j++) {
            printf("%d of %s, ", players[i].hand[j].value,
                   players[i].hand[j].type == SPADE? "Spade" :
                   players[i].hand[j].type == HEART? "Heart" :
                   players[i].hand[j].type == DIAMOND? "Diamond" : "Club");
        }
        printf("\n");
    }
}

// Function to compare player hands
int compare_hands(Card *hand1, Card *hand2) {
    int score1 = 0, score2 = 0;
    for (int i = 0; i < 5; i++) {
        score1 += hand1[i].value;
        score2 += hand2[i].value;
    }
    if (score1 == score2) {
        return 0;
    } else if (score1 > score2) {
        return 1;
    } else {
        return -1;
    }
}

// Main function
int main() {
    printf("Welcome to the C Poker Game!\n");

    // Deal cards to players
    num_players = 5;
    Card deck[MAX_CARDS];
    shuffle(deck);
    deal_cards(deck, num_players);

    // Print player hands
    print_hands();

    // Compare player hands and determine winner
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < num_players; j++) {
            if (i!= j) {
                int result = compare_hands(players[i].hand, players[j].hand);
                if (result == 1) {
                    printf("Player %d wins against Player %d!\n", i + 1, j + 1);
                } else if (result == -1) {
                    printf("Player %d wins against Player %d!\n", j + 1, i + 1);
                }
            }
        }
    }

    return 0;
}