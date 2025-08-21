//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Create a structure to represent a player.
typedef struct {
  char name[20];
  int score;
  int wins;
  int losses;
  int ties;
} player_t;

// Create a structure to represent a game.
typedef struct {
  player_t players[2];
  int current_player;
  int board[8][8];
  int winner;
} game_t;

// Create a function to initialize a game.
void init_game(game_t *game) {
  // Initialize the players.
  for (int i = 0; i < 2; i++) {
    strcpy(game->players[i].name, "");
    game->players[i].score = 0;
    game->players[i].wins = 0;
    game->players[i].losses = 0;
    game->players[i].ties = 0;
  }

  // Initialize the current player.
  game->current_player = 0;

  // Initialize the board.
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      game->board[i][j] = 0;
    }
  }

  // Initialize the winner.
  game->winner = -1;
}

// Create a function to print the game board.
void print_board(game_t *game) {
  // Print the column numbers.
  printf("   ");
  for (int i = 0; i < 8; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  // Print the board.
  for (int i = 0; i < 8; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < 8; j++) {
      printf("%d ", game->board[i][j]);
    }
    printf("\n");
  }
}

// Create a function to get the input from the current player.
int get_input(game_t *game) {
  int column;

  // Prompt the player for input.
  printf("%s's turn: ", game->players[game->current_player].name);

  // Get the player's input.
  scanf("%d", &column);

  // Validate the player's input.
  if (column < 1 || column > 8) {
    printf("Invalid input. Please enter a column number between 1 and 8.\n");
    return -1;
  }

  // Return the player's input.
  return column;
}

// Create a function to place a piece on the board.
int place_piece(game_t *game, int column) {
  // Find the first empty row in the column.
  int row;
  for (row = 7; row >= 0; row--) {
    if (game->board[row][column - 1] == 0) {
      break;
    }
  }

  // If there is no empty row in the column, return -1.
  if (row < 0) {
    return -1;
  }

  // Place the piece on the board.
  game->board[row][column - 1] = game->current_player + 1;

  // Return the row of the placed piece.
  return row;
}

// Create a function to check if there is a winner.
int check_winner(game_t *game) {
  // Check for a winner in each direction.
  for (int i = 0; i < 8; i++) {
    // Check for a winner in the horizontal direction.
    if (game->board[i][0] != 0 &&
        game->board[i][0] == game->board[i][1] &&
        game->board[i][1] == game->board[i][2] &&
        game->board[i][2] == game->board[i][3]) {
      return game->board[i][0];
    }

    // Check for a winner in the vertical direction.
    if (game->board[0][i] != 0 &&
        game->board[0][i] == game->board[1][i] &&
        game->board[1][i] == game->board[2][i] &&
        game->board[2][i] == game->board[3][i]) {
      return game->board[0][i];
    }

    // Check for a winner in the diagonal direction (top-left to bottom-right).
    if (game->board[0][0] != 0 &&
        game->board[0][0] == game->board[1][1] &&
        game->board[1][1] == game->board[2][2] &&
        game->board[2][2] == game->board[3][3]) {
      return game->board[0][0];
    }

    // Check for a winner in the diagonal direction (bottom-left to top-right).
    if (game->board[0][3] != 0 &&
        game->board[0][3] == game->board[1][2] &&
        game->board[1][2] == game->board[2][1] &&
        game->board[2][1] == game->board[3][0]) {
      return game->board[0][3];
    }
  }

  // If there is no winner, return -1.
  return -1;
}

// Create a function to play the game.
void play_game(game_t *game) {
  // Initialize the game.
  init_game(game);

  // Get the names of the players.
  printf("Player 1's name: ");
  scanf("%s", game->players[0].name);
  printf("Player 2's name: ");
  scanf("%s", game->players[1].name);

  // Play the game until there is a winner.
  while (game->winner == -1) {
    // Print the game board.
    print_board(game);

    // Get the input from the current player.
    int column = get_input(game);

    // Place the piece on the board.
    int row = place_piece(game, column);

    // Check if there is a winner.
    game->winner = check_winner(game);

    // Switch to the other player.
    game->current_player = (game->current_player + 1) % 2;
  }

  // Print the game board.
  print_board(game);

  // Announce the winner.
  if (game->winner == 1) {
    printf("%s wins!\n", game->players[0].name);
  } else if (game->winner == 2) {
    printf("%s wins!\n", game->players[1].name);
  } else {
    printf("Tie game!\n");
  }
}

// Create a function to main.
int main() {
  // Create a game.
  game_t game;

  // Play the game.
  play_game(&game);

  return 0;
}