//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 16
#define NUM_PLAYERS 2

typedef struct {
  int card_number;
  int is_flipped;
} card_t;

typedef struct {
  int player_number;
  int score;
} player_t;

card_t cards[NUM_CARDS];
player_t players[NUM_PLAYERS];

void init_game() {
  // Initialize the cards
  for (int i = 0; i < NUM_CARDS; i++) {
    cards[i].card_number = i / 2;
    cards[i].is_flipped = 0;
  }

  // Shuffle the cards
  srand(time(NULL));
  for (int i = 0; i < NUM_CARDS; i++) {
    int r = rand() % NUM_CARDS;
    card_t tmp = cards[i];
    cards[i] = cards[r];
    cards[r] = tmp;
  }

  // Initialize the players
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i].player_number = i + 1;
    players[i].score = 0;
  }
}

void print_board() {
  printf("  ");
  for (int i = 0; i < NUM_CARDS; i++) {
    printf("%2d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < NUM_CARDS; i++) {
    printf("%d ", cards[i].is_flipped ? cards[i].card_number : -1);
  }
  printf("\n");
}

int get_player_choice() {
  int choice;
  do {
    printf("Player %d, enter your choice (1-%d): ", players[0].player_number, NUM_CARDS);
    scanf("%d", &choice);
  } while (choice < 1 || choice > NUM_CARDS || cards[choice - 1].is_flipped);

  return choice;
}

int check_match(int card1, int card2) {
  return cards[card1 - 1].card_number == cards[card2 - 1].card_number;
}

void update_scores(int player, int score) {
  players[player - 1].score += score;
}

int main() {
  init_game();

  // Game loop
  while (1) {
    // Print the board
    print_board();

    // Get the player's choice
    int choice1 = get_player_choice();
    int choice2 = get_player_choice();

    // Flip the cards
    cards[choice1 - 1].is_flipped = 1;
    cards[choice2 - 1].is_flipped = 1;

    // Check for a match
    if (check_match(choice1, choice2)) {
      printf("Match!\n");
      update_scores(players[0].player_number, 1);
    } else {
      printf("No match.\n");
      cards[choice1 - 1].is_flipped = 0;
      cards[choice2 - 1].is_flipped = 0;
    }

    // Check for a winner
    int winner = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
      if (players[i].score >= NUM_CARDS / 2) {
        winner = players[i].player_number;
        break;
      }
    }

    if (winner) {
      printf("Player %d wins!\n", winner);
      break;
    }
  }

  return 0;
}