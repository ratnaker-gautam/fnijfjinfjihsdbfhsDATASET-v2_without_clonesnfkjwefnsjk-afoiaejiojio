//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum Rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE};

struct Card {
  enum Suit suit;
  enum Rank rank;
};

struct Hand {
  struct Card cards[5];
};

int compare_cards(const void *a, const void *b) {
  struct Card *card1 = (struct Card *)a;
  struct Card *card2 = (struct Card *)b;
  return card1->rank - card2->rank;
}

int main(void) {
  // Seed the random number generator
  srand(time(NULL));

  // Create a deck of cards
  struct Card deck[52];
  for (int suit = 0; suit < 4; suit++) {
    for (int rank = 0; rank < 13; rank++) {
      deck[suit * 13 + rank].suit = suit;
      deck[suit * 13 + rank].rank = rank;
    }
  }

  // Shuffle the deck
  for (int i = 0; i < 52; i++) {
    int j = rand() % 52;
    struct Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }

  // Deal a hand of five cards to the player
  struct Hand hand;
  for (int i = 0; i < 5; i++) {
    hand.cards[i] = deck[i];
  }

  // Sort the hand
  qsort(hand.cards, 5, sizeof(struct Card), compare_cards);

  // Evaluate the hand
  int best_hand = 0;
  if (hand.cards[0].rank == hand.cards[4].rank) {
    best_hand = 8;  // Royal Flush
  } else if (hand.cards[0].suit == hand.cards[4].suit) {
    if (hand.cards[0].rank == hand.cards[1].rank - 1 &&
        hand.cards[1].rank == hand.cards[2].rank - 1 &&
        hand.cards[2].rank == hand.cards[3].rank - 1) {
      best_hand = 5;  // Straight Flush
    } else {
      best_hand = 4;  // Flush
    }
  } else if (hand.cards[0].rank == hand.cards[1].rank &&
             hand.cards[1].rank == hand.cards[2].rank) {
    if (hand.cards[3].rank == hand.cards[4].rank) {
      best_hand = 7;  // Full House
    } else {
      best_hand = 3;  // Three of a Kind
    }
  } else if (hand.cards[0].rank == hand.cards[1].rank &&
             hand.cards[2].rank == hand.cards[3].rank) {
    best_hand = 6; // Two Pair
  } else if (hand.cards[0].rank == hand.cards[1].rank ||
             hand.cards[1].rank == hand.cards[2].rank ||
             hand.cards[2].rank == hand.cards[3].rank ||
             hand.cards[3].rank == hand.cards[4].rank) {
    best_hand = 2; // One Pair
  } else if (hand.cards[0].rank == hand.cards[1].rank - 1 &&
             hand.cards[1].rank == hand.cards[2].rank - 1 &&
             hand.cards[2].rank == hand.cards[3].rank - 1) {
    best_hand = 1; // Straight
  } else {
    best_hand = 0; // High Card
  }

  // Print the hand
  printf("Your hand: ");
  for (int i = 0; i < 5; i++) {
    printf("%s of %s ",
           deck[i].rank == 0 ? "Two" :
           deck[i].rank == 1 ? "Three" :
           deck[i].rank == 2 ? "Four" :
           deck[i].rank == 3 ? "Five" :
           deck[i].rank == 4 ? "Six" :
           deck[i].rank == 5 ? "Seven" :
           deck[i].rank == 6 ? "Eight" :
           deck[i].rank == 7 ? "Nine" :
           deck[i].rank == 8 ? "Ten" :
           deck[i].rank == 9 ? "Jack" :
           deck[i].rank == 10 ? "Queen" :
           deck[i].rank == 11 ? "King" : "Ace",
           deck[i].suit == 0 ? "Hearts" :
           deck[i].suit == 1 ? "Diamonds" :
           deck[i].suit == 2 ? "Clubs" : "Spades");
  }
  printf("\n");

  // Print the best hand
  printf("Best hand: ");
  switch (best_hand) {
    case 0:
      printf("High Card\n");
      break;
    case 1:
      printf("Straight\n");
      break;
    case 2:
      printf("One Pair\n");
      break;
    case 3:
      printf("Three of a Kind\n");
      break;
    case 4:
      printf("Flush\n");
      break;
    case 5:
      printf("Straight Flush\n");
      break;
    case 6:
      printf("Two Pair\n");
      break;
    case 7:
      printf("Full House\n");
      break;
    case 8:
      printf("Royal Flush\n");
      break;
  }

  return 0;
}