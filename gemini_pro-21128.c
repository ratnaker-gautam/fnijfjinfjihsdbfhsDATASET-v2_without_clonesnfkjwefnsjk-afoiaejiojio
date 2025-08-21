//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size and the number of players
#define TABLE_SIZE 10
#define NUM_PLAYERS 4

// Define the player types
typedef enum {
  PLAYER_HUMAN,
  PLAYER_AI
} player_type;

// Define the table cell types
typedef enum {
  CELL_EMPTY,
  CELL_PLAYER1,
  CELL_PLAYER2,
  CELL_PLAYER3,
  CELL_PLAYER4
} cell_type;

// Define the game state
typedef struct {
  cell_type table[TABLE_SIZE][TABLE_SIZE];
  player_type players[NUM_PLAYERS];
  int current_player;
} game_state;

// Initialize the game state
void init_game_state(game_state *state) {
  // Clear the table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      state->table[i][j] = CELL_EMPTY;
    }
  }

  // Set the player types
  for (int i = 0; i < NUM_PLAYERS; i++) {
    state->players[i] = PLAYER_HUMAN;
  }

  // Set the current player
  state->current_player = 0;
}

// Print the game state
void print_game_state(game_state *state) {
  // Print the table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      switch (state->table[i][j]) {
        case CELL_EMPTY:
          printf(" ");
          break;
        case CELL_PLAYER1:
          printf("1");
          break;
        case CELL_PLAYER2:
          printf("2");
          break;
        case CELL_PLAYER3:
          printf("3");
          break;
        case CELL_PLAYER4:
          printf("4");
          break;
      }
    }
    printf("\n");
  }

  // Print the current player
  printf("Current player: %d\n", state->current_player + 1);
}

// Get the next move from a player
int get_next_move(game_state *state, player_type player_type) {
  // If the player is human, get the move from the console
  if (player_type == PLAYER_HUMAN) {
    int move;
    printf("Enter your move (1-9): ");
    scanf("%d", &move);
    return move - 1;
  }
  // If the player is AI, generate a random move
  else {
    srand(time(NULL));
    int move = rand() % TABLE_SIZE;
    return move;
  }
}

// Apply a move to the game state
void apply_move(game_state *state, int move) {
  // Get the row and column of the move
  int row = move / TABLE_SIZE;
  int col = move % TABLE_SIZE;

  // Set the cell to the current player's symbol
  state->table[row][col] = state->current_player + 1;
}

// Check if the game is over
int is_game_over(game_state *state) {
  // Check for a win in a row
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (state->table[i][0] != CELL_EMPTY && state->table[i][0] == state->table[i][1] && state->table[i][1] == state->table[i][2]) {
      return 1;
    }
  }

  // Check for a win in a column
  for (int j = 0; j < TABLE_SIZE; j++) {
    if (state->table[0][j] != CELL_EMPTY && state->table[0][j] == state->table[1][j] && state->table[1][j] == state->table[2][j]) {
      return 1;
    }
  }

  // Check for a win in a diagonal
  if (state->table[0][0] != CELL_EMPTY && state->table[0][0] == state->table[1][1] && state->table[1][1] == state->table[2][2]) {
    return 1;
  }
  if (state->table[0][2] != CELL_EMPTY && state->table[0][2] == state->table[1][1] && state->table[1][1] == state->table[2][0]) {
    return 1;
  }

  // Check for a tie
  int num_empty_cells = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (state->table[i][j] == CELL_EMPTY) {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return 2;
  }

  // The game is not over
  return 0;
}

// Play the game
void play_game() {
  // Initialize the game state
  game_state state;
  init_game_state(&state);

  // Print the initial game state
  print_game_state(&state);

  // Play the game until it is over
  while (is_game_over(&state) == 0) {
    // Get the next move from the current player
    int move = get_next_move(&state, state.players[state.current_player]);

    // Apply the move to the game state
    apply_move(&state, move);

    // Print the updated game state
    print_game_state(&state);

    // Switch to the next player
    state.current_player = (state.current_player + 1) % NUM_PLAYERS;
  }

  // Check if the game ended in a win or a tie
  int result = is_game_over(&state);
  if (result == 1) {
    printf("Player %d wins!\n", state.current_player + 1);
  } else if (result == 2) {
    printf("Tie!\n");
  }
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}