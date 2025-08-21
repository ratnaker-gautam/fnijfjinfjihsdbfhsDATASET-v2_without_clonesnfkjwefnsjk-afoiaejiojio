//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

struct Card {
  char suit;
  char rank;
  int value;
};

typedef struct Card Card;

struct Deck {
  Card cards[52];
  int top;
};

typedef struct Deck Deck;

struct Hand {
  Deck deck;
  int hand_size;
  int score;
};

typedef struct Hand Hand;

int compare_ranks(const void* a, const void* b) {
  Card* ca = (Card*)a;
  Card* cb = (Card*)b;
  if (ca->rank < cb->rank) return -1;
  if (ca->rank > cb->rank) return 1;
  return 0;
}

int main() {
  // Initialize deck
  Deck deck;
  deck.cards[0].suit = 'S';
  deck.cards[0].rank = 'A';
  deck.cards[0].value = 14;
  deck.cards[1].suit = 'S';
  deck.cards[1].rank = '2';
  deck.cards[1].value = 2;
  //...initialize the rest of the cards in the deck

  deck.top = 0;

  // Shuffle deck
  for (int i = 0; i < 52; i++) {
    int j = rand() % (i + 1);
    Card temp = deck.cards[i];
    deck.cards[i] = deck.cards[j];
    deck.cards[j] = temp;
  }

  printf("Deck Shuffled\n");

  // Deal 5 cards to each player
  Hand player1, player2;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 5; j++) {
      if (deck.top == 0) {
        printf("Deck is empty. Deal failed.\n");
        return 0;
      }
      int index = rand() % 52;
      Card card = deck.cards[index];
      deck.top--;
      player1.deck.cards[player1.hand_size++] = card;
      player2.deck.cards[player2.hand_size++] = card;
    }
  }

  // Calculate scores
  for (int i = 0; i < player1.hand_size; i++) {
    if (player1.deck.cards[i].rank == 'A' && player1.deck.cards[i].suit == 'S') {
      player1.score += 11;
      player1.hand_size--;
    } else {
      player1.score += player1.deck.cards[i].value;
    }
  }

  for (int i = 0; i < player2.hand_size; i++) {
    if (player2.deck.cards[i].rank == 'A' && player2.deck.cards[i].suit == 'S') {
      player2.score += 11;
      player2.hand_size--;
    } else {
      player2.score += player2.deck.cards[i].value;
    }
  }

  // Sort hands by rank
  qsort(player1.deck.cards, player1.hand_size, sizeof(Card), compare_ranks);
  qsort(player2.deck.cards, player2.hand_size, sizeof(Card), compare_ranks);

  // Print scores
  printf("Player 1 Score: %d\n", player1.score);
  printf("Player 2 Score: %d\n", player2.score);

  // Determine winner
  if (player1.score > player2.score) {
    printf("Player 1 wins!\n");
  } else if (player1.score < player2.score) {
    printf("Player 2 wins!\n");
  } else {
    printf("It's a tie!\n");
  }

  return 0;
}