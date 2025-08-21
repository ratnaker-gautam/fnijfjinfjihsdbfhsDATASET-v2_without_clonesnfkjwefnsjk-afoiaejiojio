//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));

  // create the deck
  int deck[52];
  for (int i = 0; i < 52; i++) {
    deck[i] = i;
  }

  // shuffle the deck
  for (int i = 0; i < 52; i++) {
    int r = rand() % 52;
    int temp = deck[i];
    deck[i] = deck[r];
    deck[r] = temp;
  }

  // deal the cards
  int player1[5];
  int player2[5];
  for (int i = 0; i < 5; i++) {
    player1[i] = deck[i];
    player2[i] = deck[i + 5];
  }

  // evaluate the hands
  int player1_hand = evaluate_hand(player1);
  int player2_hand = evaluate_hand(player2);

  // print the hands
  printf("Player 1:\n");
  print_hand(player1);
  printf("Player 2:\n");
  print_hand(player2);

  // compare the hands
  if (player1_hand > player2_hand) {
    printf("Player 1 wins!\n");
  } else if (player1_hand == player2_hand) {
    printf("Tie!\n");
  } else {
    printf("Player 2 wins!\n");
  }

  return 0;
}

int evaluate_hand(int hand[]) {
  // sort the hand
  for (int i = 0; i < 5; i++) {
    for (int j = i + 1; j < 5; j++) {
      if (hand[i] > hand[j]) {
        int temp = hand[i];
        hand[i] = hand[j];
        hand[j] = temp;
      }
    }
  }

  // check for a royal flush
  if (hand[0] == 0 && hand[1] == 1 && hand[2] == 2 && hand[3] == 3 && hand[4] == 12) {
    return 10;
  }

  // check for a straight flush
  if (hand[0] == hand[1] - 1 && hand[1] == hand[2] - 1 && hand[2] == hand[3] - 1 && hand[3] == hand[4] - 1) {
    return 9;
  }

  // check for a four of a kind
  if (hand[0] == hand[1] && hand[1] == hand[2] && hand[2] == hand[3]) {
    return 8;
  }

  // check for a full house
  if (hand[0] == hand[1] && hand[1] == hand[2] && hand[3] == hand[4]) {
    return 7;
  }

  // check for a flush
  if (hand[0] / 4 == hand[1] / 4 && hand[1] / 4 == hand[2] / 4 && hand[2] / 4 == hand[3] / 4 && hand[3] / 4 == hand[4] / 4) {
    return 6;
  }

  // check for a straight
  if (hand[0] == hand[1] - 1 && hand[1] == hand[2] - 1 && hand[2] == hand[3] - 1 && hand[3] == hand[4] - 1) {
    return 5;
  }

  // check for a three of a kind
  if (hand[0] == hand[1] && hand[1] == hand[2]) {
    return 4;
  }

  // check for two pair
  if (hand[0] == hand[1] && hand[2] == hand[3]) {
    return 3;
  }

  // check for a pair
  if (hand[0] == hand[1]) {
    return 2;
  }

  // high card
  return 1;
}

void print_hand(int hand[]) {
  for (int i = 0; i < 5; i++) {
    int rank = hand[i] % 13;
    int suit = hand[i] / 13;
    char rank_str[3];
    char suit_str[2];
    switch (rank) {
      case 0:
        rank_str[0] = 'A';
        rank_str[1] = '\0';
        break;
      case 10:
        rank_str[0] = 'J';
        rank_str[1] = '\0';
        break;
      case 11:
        rank_str[0] = 'Q';
        rank_str[1] = '\0';
        break;
      case 12:
        rank_str[0] = 'K';
        rank_str[1] = '\0';
        break;
      default:
        rank_str[0] = rank + '2';
        rank_str[1] = '\0';
        break;
    }
    switch (suit) {
      case 0:
        suit_str[0] = 'S';
        suit_str[1] = '\0';
        break;
      case 1:
        suit_str[0] = 'H';
        suit_str[1] = '\0';
        break;
      case 2:
        suit_str[0] = 'D';
        suit_str[1] = '\0';
        break;
      case 3:
        suit_str[0] = 'C';
        suit_str[1] = '\0';
        break;
    }
    printf("%s%s ", rank_str, suit_str);
  }
  printf("\n");
}