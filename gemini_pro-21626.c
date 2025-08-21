//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_X 10
#define BOARD_Y 10

// Define the player types
#define PLAYER_1 1
#define PLAYER_2 2

// Define the game states
#define GAME_IN_PROGRESS 1
#define GAME_OVER 2

// Define the board
char board[BOARD_X][BOARD_Y];

// Define the players
int players[2];

// Define the current player
int current_player;

// Define the game state
int game_state;

// Define the winning player
int winning_player;

// Initialize the board
void init_board() {
  for (int i = 0; i < BOARD_X; i++) {
    for (int j = 0; j < BOARD_Y; j++) {
      board[i][j] = ' ';
    }
  }
}

// Initialize the players
void init_players() {
  players[0] = PLAYER_1;
  players[1] = PLAYER_2;
}

// Initialize the current player
void init_current_player() {
  current_player = players[0];
}

// Initialize the game state
void init_game_state() {
  game_state = GAME_IN_PROGRESS;
}

// Initialize the winning player
void init_winning_player() {
  winning_player = -1;
}

// Get the player's move
int get_move(int player) {
  int move;

  printf("Player %d, enter your move: ", player);
  scanf("%d", &move);

  return move;
}

// Place the player's move on the board
void place_move(int player, int move) {
  int x = move / BOARD_X;
  int y = move % BOARD_X;

  board[x][y] = player == PLAYER_1 ? 'X' : 'O';
}

// Check if the game is over
int check_game_over() {
  // Check if there is a winner
  for (int i = 0; i < BOARD_X; i++) {
    for (int j = 0; j < BOARD_Y; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i][(j + 1) % BOARD_Y] && board[i][j] == board[i][(j + 2) % BOARD_Y]) {
        winning_player = board[i][j];
        return GAME_OVER;
      }
      if (board[i][j] != ' ' && board[i][j] == board[(i + 1) % BOARD_X][j] && board[i][j] == board[(i + 2) % BOARD_X][j]) {
        winning_player = board[i][j];
        return GAME_OVER;
      }
    }
  }

  // Check if the board is full
  for (int i = 0; i < BOARD_X; i++) {
    for (int j = 0; j < BOARD_Y; j++) {
      if (board[i][j] == ' ') {
        return GAME_IN_PROGRESS;
      }
    }
  }

  return GAME_OVER;
}

// Print the board
void print_board() {
  for (int i = 0; i < BOARD_X; i++) {
    for (int j = 0; j < BOARD_Y; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Play the game
void play_game() {
  init_board();
  init_players();
  init_current_player();
  init_game_state();
  init_winning_player();

  while (game_state == GAME_IN_PROGRESS) {
    int move = get_move(current_player);
    place_move(current_player, move);
    print_board();
    game_state = check_game_over();
    if (game_state == GAME_OVER) {
      printf("Player %d wins!\n", winning_player);
    } else {
      current_player = current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
    }
  }
}

// Main function
int main() {
  srand(time(NULL));
  play_game();
  return 0;
}