//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 5
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef struct {
  int rank;
  int suit;
} Card;

typedef struct {
  Card hand[5];
  int hand_size;
} Player;

void print_card(Card card) {
  char rank_str[3];
  char suit_str[2];
  switch (card.rank) {
    case 10:
      strcpy(rank_str, "10");
      break;
    case 11:
      strcpy(rank_str, "J");
      break;
    case 12:
      strcpy(rank_str, "Q");
      break;
    case 13:
      strcpy(rank_str, "K");
      break;
    case 14:
      strcpy(rank_str, "A");
      break;
    default:
      sprintf(rank_str, "%d", card.rank);
      break;
  }
  switch (card.suit) {
    case 0:
      strcpy(suit_str, "H");
      break;
    case 1:
      strcpy(suit_str, "S");
      break;
    case 2:
      strcpy(suit_str, "C");
      break;
    case 3:
      strcpy(suit_str, "D");
      break;
  }
  printf("%s%s ", rank_str, suit_str);
}

void print_hand(Player player) {
  for (int i = 0; i < player.hand_size; i++) {
    print_card(player.hand[i]);
  }
  printf("\n");
}

int compare_cards(Card card1, Card card2) {
  if (card1.rank > card2.rank) {
    return 1;
  } else if (card1.rank < card2.rank) {
    return -1;
  } else {
    return 0;
  }
}

int compare_hands(Player player1, Player player2) {
  int result = 0;
  for (int i = 0; i < player1.hand_size; i++) {
    result = compare_cards(player1.hand[i], player2.hand[i]);
    if (result != 0) {
      return result;
    }
  }
  return result;
}

void sort_hand(Player player) {
  for (int i = 0; i < player.hand_size - 1; i++) {
    for (int j = i + 1; j < player.hand_size; j++) {
      if (compare_cards(player.hand[i], player.hand[j]) > 0) {
        Card temp = player.hand[i];
        player.hand[i] = player.hand[j];
        player.hand[j] = temp;
      }
    }
  }
}

int main() {
  srand(time(NULL));

  // Create the deck of cards
  Card deck[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    deck[i].rank = (i % NUM_RANKS) + 2;
    deck[i].suit = i / NUM_RANKS;
  }

  // Shuffle the deck
  for (int i = 0; i < NUM_CARDS; i++) {
    int j = rand() % NUM_CARDS;
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }

  // Deal the cards to the players
  Player players[NUM_PLAYERS];
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < 5; j++) {
      players[i].hand[j] = deck[i * 5 + j];
      players[i].hand_size = 5;
    }
  }

  // Sort the players' hands
  for (int i = 0; i < NUM_PLAYERS; i++) {
    sort_hand(players[i]);
  }

  // Print the players' hands
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d: ", i + 1);
    print_hand(players[i]);
  }

  // Determine the winner
  int winning_player = -1;
  for (int i = 0; i < NUM_PLAYERS; i++) {
    if (winning_player == -1 || compare_hands(players[winning_player], players[i]) < 0) {
      winning_player = i;
    }
  }

  // Print the winning hand
  printf("The winning hand is: ");
  print_hand(players[winning_player]);

  return 0;
}