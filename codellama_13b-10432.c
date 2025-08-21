//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: scalable
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_CARDS 5
#define MAX_NUM 15

// Define data structures
typedef struct {
  int num;
  int marked;
} Card;

typedef struct {
  Card cards[MAX_CARDS];
  int num_cards;
  int num_marked;
} Player;

// Function prototypes
void init_cards(Card cards[], int num_cards);
void init_player(Player *player);
void mark_card(Player *player, int num);
void print_card(Card card);
void print_player(Player player);
void check_bingo(Player player);

// Main function
int main() {
  // Initialize cards
  Card cards[MAX_CARDS];
  init_cards(cards, MAX_CARDS);

  // Initialize player
  Player player;
  init_player(&player);

  // Play game
  while (player.num_cards > 0) {
    // Draw a random number
    int num = rand() % MAX_NUM + 1;

    // Mark the number on the player's cards
    mark_card(&player, num);

    // Print the player's cards
    print_player(player);

    // Check for bingo
    check_bingo(player);
  }

  // Print final message
  printf("Game over! You have won!\n");

  return 0;
}

// Function definitions
void init_cards(Card cards[], int num_cards) {
  for (int i = 0; i < num_cards; i++) {
    cards[i].num = rand() % MAX_NUM + 1;
    cards[i].marked = 0;
  }
}

void init_player(Player *player) {
  player->num_cards = MAX_CARDS;
  player->num_marked = 0;
  for (int i = 0; i < MAX_CARDS; i++) {
    player->cards[i].num = rand() % MAX_NUM + 1;
    player->cards[i].marked = 0;
  }
}

void mark_card(Player *player, int num) {
  for (int i = 0; i < player->num_cards; i++) {
    if (player->cards[i].num == num) {
      player->cards[i].marked = 1;
      player->num_marked++;
    }
  }
}

void print_card(Card card) {
  printf("%d ", card.num);
}

void print_player(Player player) {
  printf("Player's cards: ");
  for (int i = 0; i < player.num_cards; i++) {
    print_card(player.cards[i]);
  }
  printf("\n");
}

void check_bingo(Player player) {
  // Check for horizontal bingo
  for (int i = 0; i < player.num_cards; i++) {
    if (player.cards[i].marked == 1) {
      for (int j = i + 1; j < player.num_cards; j++) {
        if (player.cards[j].marked == 0) {
          break;
        }
        if (j == player.num_cards - 1) {
          printf("Player has horizontal bingo!\n");
          player.num_cards = 0;
          break;
        }
      }
    }
  }

  // Check for vertical bingo
  for (int i = 0; i < player.num_cards; i++) {
    if (player.cards[i].marked == 1) {
      for (int j = i + 1; j < player.num_cards; j++) {
        if (player.cards[j].marked == 0) {
          break;
        }
        if (j == player.num_cards - 1) {
          printf("Player has vertical bingo!\n");
          player.num_cards = 0;
          break;
        }
      }
    }
  }
}