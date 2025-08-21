//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: future-proof
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { NUM_SUITS = 4, NUM_RANKS = 13 };

struct deck {
  char cards[NUM_SUITS * NUM_RANKS];
};

struct player {
  char hand[5];
};

/**
 * Initialize a deck of cards.
 *
 * @param deck The deck to initialize.
 */
void init_deck(struct deck *deck) {
  char suits[] = {'C', 'D', 'H', 'S'};
  char ranks[] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};

  for (int i = 0; i < NUM_SUITS; i++) {
    for (int j = 0; j < NUM_RANKS; j++) {
      deck->cards[i * NUM_RANKS + j] = suits[i] | ranks[j];
    }
  }
}

/**
 * Shuffle a deck of cards.
 *
 * @param deck The deck to shuffle.
 */
void shuffle_deck(struct deck *deck) {
  for (int i = 0; i < NUM_SUITS * NUM_RANKS; i++) {
    int j = rand() % (NUM_SUITS * NUM_RANKS);
    char temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

/**
 * Deal a hand of cards to a player.
 *
 * @param deck The deck to deal from.
 * @param player The player to deal to.
 */
void deal_hand(struct deck *deck, struct player *player) {
  for (int i = 0; i < 5; i++) {
    player->hand[i] = deck->cards[i];
  }
}

/**
 * Compare two hands of cards.
 *
 * @param hand1 The first hand to compare.
 * @param hand2 The second hand to compare.
 * @return 1 if hand1 is better than hand2, -1 if hand2 is better than hand1, or 0 if the hands are equal.
 */
int compare_hands(char hand1[], char hand2[]) {
  int hand1_rank = 0;
  int hand2_rank = 0;

  // Get the rank of each hand.
  for (int i = 0; i < 5; i++) {
    char card = hand1[i];
    char rank = card & 0x0F;
    if (rank >= '2' && rank <= '9') {
      hand1_rank += rank - '0';
    } else if (rank == 'T') {
      hand1_rank += 10;
    } else if (rank == 'J') {
      hand1_rank += 11;
    } else if (rank == 'Q') {
      hand1_rank += 12;
    } else if (rank == 'K') {
      hand1_rank += 13;
    } else if (rank == 'A') {
      hand1_rank += 14;
    }

    card = hand2[i];
    rank = card & 0x0F;
    if (rank >= '2' && rank <= '9') {
      hand2_rank += rank - '0';
    } else if (rank == 'T') {
      hand2_rank += 10;
    } else if (rank == 'J') {
      hand2_rank += 11;
    } else if (rank == 'Q') {
      hand2_rank += 12;
    } else if (rank == 'K') {
      hand2_rank += 13;
    } else if (rank == 'A') {
      hand2_rank += 14;
    }
  }

  // Compare the ranks of the hands.
  if (hand1_rank > hand2_rank) {
    return 1;
  } else if (hand2_rank > hand1_rank) {
    return -1;
  } else {
    return 0;
  }
}

/**
 * Play a game of poker.
 *
 * @param num_players The number of players to play.
 */
void play_poker(int num_players) {
  // Initialize the deck and shuffle it.
  struct deck deck;
  init_deck(&deck);
  shuffle_deck(&deck);

  // Deal a hand of cards to each player.
  struct player players[num_players];
  for (int i = 0; i < num_players; i++) {
    deal_hand(&deck, &players[i]);
  }

  // Compare the hands of the players.
  int best_hand = 0;
  for (int i = 1; i < num_players; i++) {
    int result = compare_hands(players[best_hand].hand, players[i].hand);
    if (result < 0) {
      best_hand = i;
    }
  }

  // Print the winning hand.
  printf("The winning hand is:\n");
  for (int i = 0; i < 5; i++) {
    printf("%c", players[best_hand].hand[i]);
  }
  printf("\n");
}

int main(int argc, char *argv[]) {
  // Seed the random number generator.
  srand(time(NULL));

  // Play a game of poker with 2 players.
  play_poker(2);

  return 0;
}