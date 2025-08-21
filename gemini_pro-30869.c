//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player types
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define STATE_PLAYING 0
#define STATE_PLAYER_1_WINS 1
#define STATE_PLAYER_2_WINS 2
#define STATE_DRAW 3

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if the game is over
int check_game_over() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER_1) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return STATE_PLAYER_1_WINS;
    }
    count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER_2) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return STATE_PLAYER_2_WINS;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == PLAYER_1) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return STATE_PLAYER_1_WINS;
    }
    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == PLAYER_2) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return STATE_PLAYER_2_WINS;
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == PLAYER_1) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return STATE_PLAYER_1_WINS;
  }
  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == PLAYER_2) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return STATE_PLAYER_2_WINS;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - i - 1] == PLAYER_1) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return STATE_PLAYER_1_WINS;
  }
  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - i - 1] == PLAYER_2) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return STATE_PLAYER_2_WINS;
  }

  // Check for a draw
  int count_empty = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        count_empty++;
      }
    }
  }
  if (count_empty == 0) {
    return STATE_DRAW;
  }

  // The game is still playing
  return STATE_PLAYING;
}

// Get the player's move
int get_player_move(char player) {
  int move;
  do {
    printf("Player %c, enter your move (1-%d): ", player, BOARD_SIZE * BOARD_SIZE);
    scanf("%d", &move);
  } while (move < 1 || move > BOARD_SIZE * BOARD_SIZE || board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] != ' ');
  return move;
}

// Play the game
void play_game() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Set the current player
  char current_player = PLAYER_1;

  // Play the game until it is over
  int game_state = STATE_PLAYING;
  while (game_state == STATE_PLAYING) {
    // Get the player's move
    int move = get_player_move(current_player);

    // Place the player's move on the board
    board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] = current_player;

    // Check if the game is over
    game_state = check_game_over();

    // Switch the current player
    if (current_player == PLAYER_1) {
      current_player = PLAYER_2;
    } else {
      current_player = PLAYER_1;
    }
  }

  // Print the final game board
  print_board();

  // Print the game结果
  switch (game_state) {
    case STATE_PLAYER_1_WINS:
      printf("Player 1 wins!\n");
      break;
    case STATE_PLAYER_2_WINS:
      printf("Player 2 wins!\n");
      break;
    case STATE_DRAW:
      printf("Draw!\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}