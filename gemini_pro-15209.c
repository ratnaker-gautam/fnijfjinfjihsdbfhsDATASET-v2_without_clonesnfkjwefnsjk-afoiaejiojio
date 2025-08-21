//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: introspective
// Hey there, welcome to my little poker game! It's not the fanciest, but it'll keep you entertained for a bit.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Let's define our deck of cards.
enum Suit {
  HEARTS,
  DIAMONDS,
  CLUBS,
  SPADES
};

enum Rank {
  ACE,
  TWO,
  THREE,
  FOUR,
  FIVE,
  SIX,
  SEVEN,
  EIGHT,
  NINE,
  TEN,
  JACK,
  QUEEN,
  KING
};

struct Card {
  enum Suit suit;
  enum Rank rank;
};

// And now, let's create our deck.
struct Deck {
  struct Card cards[52];
};

// We'll need a way to shuffle our deck.
void shuffleDeck(struct Deck *deck) {
  srand(time(NULL));

  for (int i = 0; i < 52; i++) {
    int j = rand() % 52;

    struct Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

// Let's deal some cards to our players.
void dealCards(struct Deck *deck, struct Card *player1, struct Card *player2) {
  player1->suit = deck->cards[0].suit;
  player1->rank = deck->cards[0].rank;

  player2->suit = deck->cards[1].suit;
  player2->rank = deck->cards[1].rank;

  // We've dealt two cards, so let's remove them from the deck.
  for (int i = 0; i < 52; i++) {
    if (deck->cards[i].suit == player1->suit && deck->cards[i].rank == player1->rank) {
      deck->cards[i] = deck->cards[51];
      deck->cards[51] = deck->cards[i];
      break;
    }
  }

  for (int i = 0; i < 52; i++) {
    if (deck->cards[i].suit == player2->suit && deck->cards[i].rank == player2->rank) {
      deck->cards[i] = deck->cards[51];
      deck->cards[51] = deck->cards[i];
      break;
    }
  }
}

// Time to compare our cards and see who wins.
int compareCards(struct Card *player1, struct Card *player2) {
  if (player1->rank > player2->rank) {
    return 1;
  } else if (player1->rank < player2->rank) {
    return 2;
  } else {
    return 0;
  }
}

// Let's play a game!
int main() {
  // First, we need to create our deck of cards.
  struct Deck deck;

  // Now, let's shuffle it up.
  shuffleDeck(&deck);

  // Time to deal some cards to our players.
  struct Card player1;
  struct Card player2;
  dealCards(&deck, &player1, &player2);

  // Let's see who's the lucky winner.
  int result = compareCards(&player1, &player2);

  // And finally, let's announce the winner.
  if (result == 1) {
    printf("Player 1 wins!\n");
  } else if (result == 2) {
    printf("Player 2 wins!\n");
  } else {
    printf("It's a tie!\n");
  }

  return 0;
}