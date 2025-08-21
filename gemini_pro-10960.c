//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the game state
typedef struct {
  int player_count;
  int player_scores[MAX_PLAYERS];
  int current_player;
  int target_score;
} game_state;

// Initialize the game state
void init_game(game_state *state) {
  state->player_count = 0;
  for (int i = 0; i < MAX_PLAYERS; i++) {
    state->player_scores[i] = 0;
  }
  state->current_player = 0;
  state->target_score = 100;
}

// Add a player to the game
void add_player(game_state *state, int player_id) {
  if (state->player_count < MAX_PLAYERS) {
    state->player_scores[state->player_count] = 0;
    state->player_count++;
  } else {
    printf("Error: cannot add more than %d players\n", MAX_PLAYERS);
  }
}

// Remove a player from the game
void remove_player(game_state *state, int player_id) {
  for (int i = 0; i < state->player_count; i++) {
    if (state->player_scores[i] == player_id) {
      for (int j = i + 1; j < state->player_count; j++) {
        state->player_scores[j - 1] = state->player_scores[j];
      }
      state->player_count--;
      break;
    }
  }
}

// Get the current player's score
int get_current_player_score(game_state *state) {
  return state->player_scores[state->current_player];
}

// Set the current player's score
void set_current_player_score(game_state *state, int score) {
  state->player_scores[state->current_player] = score;
}

// Get the current player's ID
int get_current_player_id(game_state *state) {
  return state->current_player;
}

// Set the current player's ID
void set_current_player_id(game_state *state, int player_id) {
  state->current_player = player_id;
}

// Get the target score
int get_target_score(game_state *state) {
  return state->target_score;
}

// Set the target score
void set_target_score(game_state *state, int score) {
  state->target_score = score;
}

// Check if the game is over
int is_game_over(game_state *state) {
  for (int i = 0; i < state->player_count; i++) {
    if (state->player_scores[i] >= state->target_score) {
      return 1;
    }
  }
  return 0;
}

// Get the winner of the game
int get_winner(game_state *state) {
  int winner_id = -1;
  int max_score = -1;
  for (int i = 0; i < state->player_count; i++) {
    if (state->player_scores[i] > max_score) {
      winner_id = i;
      max_score = state->player_scores[i];
    }
  }
  return winner_id;
}

// Print the game state
void print_game_state(game_state *state) {
  printf("Game state:\n");
  printf("  Player count: %d\n", state->player_count);
  for (int i = 0; i < state->player_count; i++) {
    printf("  Player %d score: %d\n", i, state->player_scores[i]);
  }
  printf("  Current player: %d\n", state->current_player);
  printf("  Target score: %d\n", state->target_score);
}

// Main game loop
int main() {
  // Initialize the game state
  game_state state;
  init_game(&state);

  // Add some players to the game
  add_player(&state, 0);
  add_player(&state, 1);
  add_player(&state, 2);

  // Print the initial game state
  print_game_state(&state);

  // Start the game loop
  while (!is_game_over(&state)) {
    // Get the current player's input
    int roll = rand() % 6 + 1;
    printf("Player %d rolls a %d\n", get_current_player_id(&state), roll);

    // Update the current player's score
    int new_score = get_current_player_score(&state) + roll;
    set_current_player_score(&state, new_score);

    // Check if the current player has won
    if (new_score >= get_target_score(&state)) {
      printf("Player %d wins!\n", get_current_player_id(&state));
      break;
    }

    // Switch to the next player
    set_current_player_id(&state, (get_current_player_id(&state) + 1) % state.player_count);
  }

  // Print the final game state
  print_game_state(&state);

  return 0;
}