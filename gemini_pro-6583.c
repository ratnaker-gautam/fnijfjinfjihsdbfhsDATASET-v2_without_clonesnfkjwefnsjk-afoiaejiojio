//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card suits and ranks
char suits[] = {'♠', '♣', '♥', '♦'};
char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};

// Card structure
typedef struct Card {
  char suit;
  char rank;
  int value;
} Card;

// Player structure
typedef struct Player {
  char name[20];
  Card hand[5];
  int hand_value;
} Player;

// Function to generate a random card
Card generate_card() {
  int suit = rand() % 4;
  int rank = rand() % 13;
  Card card = {suits[suit], ranks[rank], rank + 2};
  return card;
}

// Function to deal cards to a player
void deal_cards(Player *player) {
  for (int i = 0; i < 5; i++) {
    player->hand[i] = generate_card();
  }
}

// Function to compare two hands
int compare_hands(Player *player1, Player *player2) {
  // Calculate hand values
  player1->hand_value = 0;
  player2->hand_value = 0;
  for (int i = 0; i < 5; i++) {
    player1->hand_value += player1->hand[i].value;
    player2->hand_value += player2->hand[i].value;
  }

  // Check for tie
  if (player1->hand_value == player2->hand_value) {
    return 0;
  }

  // Return the winner
  return (player1->hand_value > player2->hand_value) ? 1 : -1;
}

// Function to print a player's hand
void print_hand(Player *player) {
  for (int i = 0; i < 5; i++) {
    printf("%c%c ", player->hand[i].rank, player->hand[i].suit);
  }
  printf("\n");
}

// Function to play a game of poker
void play_game() {
  // Initialize players
  Player player1 = {"Player 1"};
  Player player2 = {"Player 2"};

  // Deal cards to players
  deal_cards(&player1);
  deal_cards(&player2);

  // Print player hands
  printf("Player 1 hand: ");
  print_hand(&player1);
  printf("Player 2 hand: ");
  print_hand(&player2);

  // Compare hands
  int result = compare_hands(&player1, &player2);

  // Print winner
  if (result == 0) {
    printf("Tie!");
  } else if (result == 1) {
    printf("Player 1 wins!");
  } else {
    printf("Player 2 wins!");
  }
}

// Main function
int main() {
  // Seed random number generator
  srand(time(NULL));

  // Play a game of poker
  play_game();

  return 0;
}