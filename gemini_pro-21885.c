//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#define MAX 52

typedef enum {FOLD, CALL, RAISE, CHECK} Action;
typedef enum {RANK1, RANK2, RANK3, RANK4, RANK5, SUIT1, SUIT2, SUIT3, SUIT4, SUIT5} CardIndex;

typedef struct {
  int val;
  char suit;
} Card;

typedef struct {
  Card hand[5];
  int balance;
} Player;

Card deck[MAX];
int num_players;
Player players[MAX];
int pot;
int small_blind;
int big_blind;
int current_player;
int to_call;

void init_deck() {
  int i, j;
  for (i = 0; i < MAX; i++) {
    deck[i].val = i % 13 + 1;
    deck[i].suit = "CDHS"[i / 13];
  }
}

void shuffle_deck() {
  int i, j;
  Card temp;
  for (i = 0; i < MAX; i++) {
    j = rand() % MAX;
    temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal_hands() {
  int i, j;
  for (i = 0; i < num_players; i++) {
    for (j = 0; j < 5; j++) {
      players[i].hand[j] = deck[i * 5 + j];
    }
  }
}

void print_hand(Card hand[5]) {
  int i;
  for (i = 0; i < 5; i++) {
    printf("%c%c ", hand[i].val + '0', hand[i].suit);
  }
  putchar('\n');
}

int compare_hands(Card hand1[5], Card hand2[5]) {
  int i;
  for (i = 0; i < 5; i++) {
    if (hand1[i].val != hand2[i].val) {
      return hand1[i].val - hand2[i].val;
    }
  }
  return 0;
}

int get_action() {
  int action;
  printf("Enter action (f/c/r/ch): ");
  scanf(" %c", &action);
  switch (action) {
    case 'f':
      return FOLD;
    case 'c':
      return CALL;
    case 'r':
      return RAISE;
    case 'ch':
      return CHECK;
    default:
      return -1;
  }
}

void play_hand() {
  int i, action;
  for (i = 0; i < num_players; i++) {
    current_player = i;
    if (players[i].balance > 0) {
      printf("Player %d: ", i + 1);
      print_hand(players[i].hand);
      action = get_action();
      switch (action) {
        case FOLD:
          players[i].balance = 0;
          break;
        case CALL:
          players[i].balance -= to_call;
          pot += to_call;
          break;
        case RAISE:
          int raise_amount;
          printf("Enter raise amount: ");
          scanf(" %d", &raise_amount);
          players[i].balance -= raise_amount;
          pot += raise_amount;
          to_call = raise_amount;
          break;
        case CHECK:
          if (to_call == 0) {
            break;
          }
          // else fall through
        default:
          printf("Invalid action\n");
          break;
      }
    }
  }
}

int get_winner() {
  int i, winner = -1, best_hand = -1;
  for (i = 0; i < num_players; i++) {
    if (players[i].balance > 0) {
      int hand_value = compare_hands(players[i].hand, deck);
      if (hand_value > best_hand) {
        best_hand = hand_value;
        winner = i;
      }
    }
  }
  return winner;
}

int main() {
  srand(time(NULL));
  init_deck();
  shuffle_deck();
  printf("Enter number of players: ");
  scanf(" %d", &num_players);
  int i;
  for (i = 0; i < num_players; i++) {
    players[i].balance = 1000;
  }
  small_blind = 10;
  big_blind = 20;
  to_call = big_blind;
  deal_hands();
  play_hand();
  int winner = get_winner();
  printf("Player %d wins the pot of %d\n", winner + 1, pot);
  return 0;
}