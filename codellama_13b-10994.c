//Code Llama-13B DATASET v1.0 Category: Poker Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_PLAYERS 5
#define NUM_CARDS 52
#define NUM_DECKS 1

typedef struct {
  int value;
  char suit;
} Card;

typedef struct {
  Card cards[NUM_CARDS];
  int num_cards;
} Deck;

typedef struct {
  Card hand[NUM_CARDS];
  int num_cards;
} Player;

Deck create_deck() {
  Deck deck;
  deck.num_cards = 0;

  for (int i = 0; i < NUM_CARDS; i++) {
    Card card;
    card.value = i % 13 + 1;
    card.suit = (i / 13) + 'A';
    deck.cards[deck.num_cards++] = card;
  }

  return deck;
}

void shuffle_deck(Deck *deck) {
  srand(time(NULL));

  for (int i = 0; i < NUM_CARDS; i++) {
    int rand_index = rand() % (NUM_CARDS - i) + i;
    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[rand_index];
    deck->cards[rand_index] = temp;
  }
}

void deal_cards(Deck *deck, Player *players) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < NUM_CARDS; j++) {
      players[i].hand[j] = deck->cards[deck->num_cards - 1];
      deck->num_cards--;
    }
  }
}

int get_value(Card card) {
  if (card.value == 1) {
    return 11;
  } else if (card.value > 10) {
    return 10;
  } else {
    return card.value;
  }
}

void print_card(Card card) {
  printf("%d%c ", get_value(card), card.suit);
}

void print_hand(Player player) {
  printf("Hand: ");
  for (int i = 0; i < player.num_cards; i++) {
    print_card(player.hand[i]);
  }
  printf("\n");
}

int main() {
  Deck deck = create_deck();
  shuffle_deck(&deck);

  Player players[NUM_PLAYERS];
  deal_cards(&deck, players);

  for (int i = 0; i < NUM_PLAYERS; i++) {
    print_hand(players[i]);
  }

  return 0;
}