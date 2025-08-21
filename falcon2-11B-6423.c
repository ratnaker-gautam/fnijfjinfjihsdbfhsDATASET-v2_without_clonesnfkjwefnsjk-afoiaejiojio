//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Card {
  char suit[2];
  char rank[2];
} Card;

Card createCard(char suit, char rank) {
  Card card;
  card.suit[0] = suit;
  card.suit[1] = '\0';
  card.rank[0] = rank;
  card.rank[1] = '\0';
  return card;
}

Card compareCards(Card c1, Card c2) {
  if (strcmp(c1.suit, c2.suit) < 0) {
    return c1;
  } else if (strcmp(c1.suit, c2.suit) > 0) {
    return c2;
  } else {
    if (strcmp(c1.rank, c2.rank) < 0) {
      return c1;
    } else {
      return c2;
    }
  }
}

Card randomCard() {
  srand(time(0));
  char suit[2];
  char rank[2];
  suit[0] = rand() % 4 + 'A';
  suit[1] = '\0';
  rank[0] = rand() % 13 + '2';
  rank[1] = '\0';
  return createCard(suit, rank);
}

int main() {
  Card deck[] = {createCard('H', 'A'), createCard('D', 'A'), createCard('C', 'A'), createCard('S', 'A'), createCard('H', 'K'), createCard('D', 'K'), createCard('C', 'K'), createCard('S', 'K'), createCard('H', 'Q'), createCard('D', 'Q'), createCard('C', 'Q'), createCard('S', 'Q'), createCard('H', 'J'), createCard('D', 'J'), createCard('C', 'J'), createCard('S', 'J'), createCard('H', 'T'), createCard('D', 'T'), createCard('C', 'T'), createCard('S', 'T')};
  int numCards = sizeof(deck) / sizeof(Card);

  int n = numCards;
  Card playerHand[5];
  Card dealerHand[5];

  for (int i = 0; i < 5; i++) {
    playerHand[i] = deck[i];
    dealerHand[i] = deck[i];
  }

  int playerScore = 0;
  int dealerScore = 0;
  int playerWins = 0;
  int dealerWins = 0;

  for (int i = 0; i < n; i++) {
    if (i % 2 == 0) {
      playerHand[0] = deck[i];
      playerHand[1] = deck[i];
      playerHand[2] = deck[i];
      playerHand[3] = deck[i];
      playerHand[4] = deck[i];

      playerScore = 0;
      for (int j = 0; j < 5; j++) {
        playerScore += playerHand[j].rank[0] - '2';
        if (playerScore > 9) {
          playerScore = playerScore % 10;
        }
      }

      printf("Player Hand: %s %s %s %s %s\n", playerHand[0].suit, playerHand[0].rank, playerHand[1].suit, playerHand[1].rank, playerHand[2].suit, playerHand[2].rank);
      printf("Player Score: %d\n", playerScore);

      if (playerScore == 21) {
        playerWins++;
      }
    } else {
      dealerHand[0] = deck[i];
      dealerHand[1] = deck[i];
      dealerHand[2] = deck[i];
      dealerHand[3] = deck[i];
      dealerHand[4] = deck[i];

      dealerScore = 0;
      for (int j = 0; j < 5; j++) {
        dealerScore += dealerHand[j].rank[0] - '2';
        if (dealerScore > 9) {
          dealerScore = dealerScore % 10;
        }
      }

      printf("Dealer Hand: %s %s %s %s %s\n", dealerHand[0].suit, dealerHand[0].rank, dealerHand[1].suit, dealerHand[1].rank, dealerHand[2].suit, dealerHand[2].rank);
      printf("Dealer Score: %d\n", dealerScore);

      if (dealerScore == 21) {
        dealerWins++;
      }
    }
  }

  printf("Player Wins: %d\n", playerWins);
  printf("Dealer Wins: %d\n", dealerWins);

  return 0;
}