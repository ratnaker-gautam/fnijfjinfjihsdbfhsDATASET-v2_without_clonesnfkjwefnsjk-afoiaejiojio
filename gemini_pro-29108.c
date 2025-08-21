//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card suits and ranks
enum suit { CLUBS, DIAMONDS, HEARTS, SPADES };
enum rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

// Card structure
struct card {
  enum suit suit;
  enum rank rank;
};

// Deck of cards
struct deck {
  struct card cards[52];
  int top;
};

// Function to initialize a deck of cards
void init_deck(struct deck *deck) {
  int i = 0;
  for (enum suit suit = CLUBS; suit <= SPADES; suit++) {
    for (enum rank rank = TWO; rank <= ACE; rank++) {
      deck->cards[i].suit = suit;
      deck->cards[i].rank = rank;
      i++;
    }
  }
  deck->top = 51;
}

// Function to shuffle a deck of cards
void shuffle_deck(struct deck *deck) {
  int i, j;
  struct card temp;
  for (i = 0; i < 52; i++) {
    j = rand() % 52;
    temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

// Function to deal a card from the top of the deck
struct card deal_card(struct deck *deck) {
  return deck->cards[deck->top--];
}

// Function to check if a hand has blackjack
int has_blackjack(struct card hand[2]) {
  return (hand[0].rank == ACE && hand[1].rank == TEN) ||
         (hand[0].rank == TEN && hand[1].rank == ACE);
}

// Function to calculate the score of a hand
int calc_score(struct card hand[5]) {
  int score = 0;
  for (int i = 0; i < 5; i++) {
    if (hand[i].rank >= TWO && hand[i].rank <= NINE) {
      score += hand[i].rank + 1;
    } else if (hand[i].rank == TEN || hand[i].rank == JACK ||
               hand[i].rank == QUEEN || hand[i].rank == KING) {
      score += 10;
    } else if (hand[i].rank == ACE) {
      score += 11;
    }
  }
  return score;
}

// Function to print a card
void print_card(struct card card) {
  char *suit_names[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
  char *rank_names[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight",
                        "Nine", "Ten", "Jack", "Queen", "King", "Ace"};
  printf("%s of %s\n", rank_names[card.rank], suit_names[card.suit]);
}

// Function to print a hand
void print_hand(struct card hand[5]) {
  for (int i = 0; i < 5; i++) {
    print_card(hand[i]);
  }
}

// Function to play a round of blackjack
void play_blackjack() {
  // Initialize and shuffle the deck
  struct deck deck;
  init_deck(&deck);
  shuffle_deck(&deck);

  // Deal the initial hands
  struct card player_hand[5];
  struct card dealer_hand[5];
  player_hand[0] = deal_card(&deck);
  player_hand[1] = deal_card(&deck);
  dealer_hand[0] = deal_card(&deck);
  dealer_hand[1] = deal_card(&deck);

  // Check if either player has blackjack
  if (has_blackjack(player_hand)) {
    printf("Player has blackjack!\n");
  } else if (has_blackjack(dealer_hand)) {
    printf("Dealer has blackjack!\n");
  } else {
    // Play the game

    // Player's turn
    int player_score = calc_score(player_hand);
    while (player_score < 21) {
      printf("Your hand:\n");
      print_hand(player_hand);
      printf("Your score: %d\n", player_score);
      printf("Hit (h) or stand (s)? ");
      char choice;
      scanf(" %c", &choice);
      if (choice == 'h') {
        player_hand[player_score++] = deal_card(&deck);
      } else if (choice == 's') {
        break;
      } else {
        printf("Invalid choice. Please enter 'h' or 's'.\n");
      }
    }

    // Dealer's turn
    int dealer_score = calc_score(dealer_hand);
    while (dealer_score < 17) {
      dealer_hand[dealer_score++] = deal_card(&deck);
    }

    // Determine the winner
    if (player_score > 21) {
      printf("Player bust!\n");
    } else if (dealer_score > 21) {
      printf("Dealer bust!\n");
    } else if (player_score == dealer_score) {
      printf("Push!\n");
    } else if (player_score > dealer_score) {
      printf("Player wins!\n");
    } else {
      printf("Dealer wins!\n");
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a round of blackjack
  play_blackjack();

  return 0;
}