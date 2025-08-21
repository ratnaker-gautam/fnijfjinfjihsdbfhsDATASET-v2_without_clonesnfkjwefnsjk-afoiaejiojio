//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND_SIZE 10

typedef struct {
  int value;
  char suit;
} Card;

typedef struct {
  Card cards[MAX_HAND_SIZE];
  int num_cards;
} Hand;

typedef struct {
  int score;
  Hand hand;
} Player;

void shuffle_deck(Card deck[]) {
  int i, j;
  for (i = 0; i < MAX_CARDS; i++) {
    j = rand() % MAX_CARDS;
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal_cards(Player players[], Card deck[]) {
  int i, j;
  for (i = 0; i < MAX_PLAYERS; i++) {
    for (j = 0; j < MAX_HAND_SIZE; j++) {
      players[i].hand.cards[j] = deck[j];
      players[i].hand.num_cards++;
    }
  }
}

void print_hand(Player player) {
  int i;
  for (i = 0; i < player.hand.num_cards; i++) {
    printf("%d%c ", player.hand.cards[i].value, player.hand.cards[i].suit);
  }
  printf("\n");
}

int calculate_score(Player player) {
  int i, score = 0;
  for (i = 0; i < player.hand.num_cards; i++) {
    if (player.hand.cards[i].value == 1) {
      score += 11;
    } else if (player.hand.cards[i].value > 10) {
      score += 10;
    } else {
      score += player.hand.cards[i].value;
    }
  }
  return score;
}

void print_winner(Player players[]) {
  int i, winner = 0;
  for (i = 1; i < MAX_PLAYERS; i++) {
    if (players[i].score > players[winner].score) {
      winner = i;
    }
  }
  printf("The winner is player %d with a score of %d\n", winner + 1, players[winner].score);
}

int main() {
  srand(time(NULL));
  Card deck[MAX_CARDS];
  Player players[MAX_PLAYERS];
  int i;
  for (i = 0; i < MAX_CARDS; i++) {
    deck[i].value = (i % 13) + 1;
    deck[i].suit = "SHCD"[i / 13];
  }
  shuffle_deck(deck);
  deal_cards(players, deck);
  for (i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %d:\n", i + 1);
    print_hand(players[i]);
    players[i].score = calculate_score(players[i]);
    printf("Score: %d\n", players[i].score);
    printf("\n");
  }
  print_winner(players);
  return 0;
}