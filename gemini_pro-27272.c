//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

struct Player {
  char name[20];
  int hand[MAX_CARDS];
  int hand_size;
};

struct Game {
  struct Player players[MAX_PLAYERS];
  int deck[MAX_CARDS];
  int deck_size;
  int current_player;
  int current_card;
};

void init_game(struct Game *game) {
  // Initialize the players
  for (int i = 0; i < MAX_PLAYERS; i++) {
    sprintf(game->players[i].name, "Player %d", i + 1);
    game->players[i].hand_size = 0;
  }

  // Initialize the deck
  for (int i = 0; i < MAX_CARDS; i++) {
    game->deck[i] = i;
  }
  game->deck_size = MAX_CARDS;

  // Shuffle the deck
  for (int i = 0; i < MAX_CARDS; i++) {
    int r = rand() % MAX_CARDS;
    int tmp = game->deck[i];
    game->deck[i] = game->deck[r];
    game->deck[r] = tmp;
  }

  // Deal the cards
  for (int i = 0; i < MAX_PLAYERS; i++) {
    for (int j = 0; j < 5; j++) {
      game->players[i].hand[game->players[i].hand_size++] = game->deck[game->deck_size--];
    }
  }

  // Set the current player
  game->current_player = 0;

  // Set the current card
  game->current_card = game->deck[game->deck_size--];
}

void print_game(struct Game *game) {
  // Print the players
  for (int i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %s: ", game->players[i].name);
    for (int j = 0; j < game->players[i].hand_size; j++) {
      printf("%d ", game->players[i].hand[j]);
    }
    printf("\n");
  }

  // Print the deck
  printf("Deck: ");
  for (int i = 0; i < game->deck_size; i++) {
    printf("%d ", game->deck[i]);
  }
  printf("\n");

  // Print the current player
  printf("Current player: %s\n", game->players[game->current_player].name);

  // Print the current card
  printf("Current card: %d\n", game->current_card);
}

int play_card(struct Game *game, int player, int card) {
  // Check if the player has the card
  int found = 0;
  for (int i = 0; i < game->players[player].hand_size; i++) {
    if (game->players[player].hand[i] == card) {
      found = 1;
      break;
    }
  }

  // If the player does not have the card, return an error
  if (!found) {
    return -1;
  }

  // Remove the card from the player's hand
  for (int i = 0; i < game->players[player].hand_size; i++) {
    if (game->players[player].hand[i] == card) {
      game->players[player].hand[i] = game->players[player].hand[game->players[player].hand_size - 1];
      game->players[player].hand_size--;
      break;
    }
  }

  // Set the current card to the played card
  game->current_card = card;

  // Advance the current player
  game->current_player = (game->current_player + 1) % MAX_PLAYERS;

  return 0;
}

int draw_card(struct Game *game, int player) {
  // Check if the deck is empty
  if (game->deck_size == 0) {
    return -1;
  }

  // Add the top card of the deck to the player's hand
  game->players[player].hand[game->players[player].hand_size++] = game->deck[game->deck_size--];

  return 0;
}

int main() {
  // Initialize the game
  struct Game game;
  init_game(&game);

  // Print the game state
  print_game(&game);

  // Run the game loop
  while (1) {
    // Get the player's input
    int player = game.current_player;
    int card;
    printf("Player %s's turn: ", game.players[player].name);
    scanf("%d", &card);

    // Play the card
    if (play_card(&game, player, card) == 0) {
      // Print the game state
      print_game(&game);
    } else {
      // Draw a card
      if (draw_card(&game, player) == 0) {
        // Print the game state
        print_game(&game);
      } else {
        // The player has lost
        printf("Player %s has lost!\n", game.players[player].name);
        break;
      }
    }

    // Check if the game is over
    int winner = -1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
      if (game.players[i].hand_size == 0) {
        winner = i;
        break;
      }
    }

    if (winner != -1) {
      printf("Player %s has won!\n", game.players[winner].name);
      break;
    }
  }

  return 0;
}