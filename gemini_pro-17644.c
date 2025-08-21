//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the suits and ranks of the cards
char suits[] = {'H', 'S', 'C', 'D'};
char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};

// Define the structure of a card
typedef struct card {
  char suit;
  char rank;
} card;

// Define the structure of a deck of cards
typedef struct deck {
  card cards[52];
  int size;
} deck;

// Create a new deck of cards
deck create_deck() {
  deck new_deck;
  new_deck.size = 52;
  int index = 0;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 13; j++) {
      new_deck.cards[index].suit = suits[i];
      new_deck.cards[index].rank = ranks[j];
      index++;
    }
  }
  return new_deck;
}

// Shuffle the deck of cards
void shuffle_deck(deck *deck) {
  for (int i = 0; i < deck->size; i++) {
    int random_index = rand() % deck->size;
    card temp = deck->cards[i];
    deck->cards[i] = deck->cards[random_index];
    deck->cards[random_index] = temp;
  }
}

// Deal a card from the deck
card deal_card(deck *deck) {
  card top_card = deck->cards[deck->size - 1];
  deck->size--;
  return top_card;
}

// Compare two cards
int compare_cards(card card1, card card2) {
  if (card1.rank == card2.rank) {
    return 0;
  } else if (card1.rank > card2.rank) {
    return 1;
  } else {
    return -1;
  }
}

// Play a game of poker
void play_poker() {
  // Create a new deck of cards
  deck deck = create_deck();

  // Shuffle the deck
  shuffle_deck(&deck);

  // Deal two cards to each player
  card player1_card1 = deal_card(&deck);
  card player1_card2 = deal_card(&deck);
  card player2_card1 = deal_card(&deck);
  card player2_card2 = deal_card(&deck);

  // Compare the two players' hands
  int result = compare_cards(player1_card1, player2_card1);
  if (result == 0) {
    result = compare_cards(player1_card2, player2_card2);
  }

  // Print the results of the game
  if (result == 0) {
    printf("Tie!\n");
  } else if (result == 1) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of poker
  play_poker();

  return 0;
}