//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

typedef struct {
  int number;
  int suit;
} Card;

typedef struct {
  Card cards[MAX_CARDS];
  int num_cards;
} Deck;

typedef struct {
  Card cards[MAX_CARDS];
  int num_cards;
} Hand;

typedef struct {
  int player_id;
  Hand hand;
} Player;

void shuffle_deck(Deck *deck) {
  for (int i = 0; i < MAX_CARDS; i++) {
    int j = rand() % MAX_CARDS;

    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

void deal_cards(Deck *deck, Player *players, int num_players) {
  for (int i = 0; i < num_players; i++) {
    for (int j = 0; j < MAX_CARDS / num_players; j++) {
      players[i].hand.cards[j] = deck->cards[i * MAX_CARDS / num_players + j];
      players[i].hand.num_cards++;
    }
  }
}

void print_hand(Hand hand) {
  for (int i = 0; i < hand.num_cards; i++) {
    printf("%d%c ", hand.cards[i].number, hand.cards[i].suit);
  }
  printf("\n");
}

void print_players(Player *players, int num_players) {
  for (int i = 0; i < num_players; i++) {
    printf("Player %d: ", players[i].player_id);
    print_hand(players[i].hand);
  }
}

int main() {
  srand(time(NULL));

  Deck deck;
  for (int i = 0; i < MAX_CARDS; i++) {
    deck.cards[i].number = i % 13 + 1;
    deck.cards[i].suit = i / 13 + 1;
  }

  shuffle_deck(&deck);

  Player players[MAX_PLAYERS];
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i].player_id = i + 1;
  }

  deal_cards(&deck, players, MAX_PLAYERS);

  print_players(players, MAX_PLAYERS);

  return 0;
}