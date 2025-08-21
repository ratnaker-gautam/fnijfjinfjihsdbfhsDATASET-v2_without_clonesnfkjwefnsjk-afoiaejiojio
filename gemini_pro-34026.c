//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 8

// Define the number of players
#define NUM_PLAYERS 2

// Define the player colors
#define PLAYER_1_COLOR 'R'
#define PLAYER_2_COLOR 'B'

// Define the game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_1_WINS 1
#define GAME_STATE_PLAYER_2_WINS 2
#define GAME_STATE_DRAW 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
int current_player = PLAYER_1_COLOR;

// Define the game state
int game_state = GAME_STATE_PLAYING;

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Get the player's move
int get_move() {
  int move;
  while (1) {
    printf("%c's move: ", current_player);
    scanf("%d", &move);
    if (move >= 1 && move <= BOARD_SIZE) {
      return move - 1;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
}

// Make a move
void make_move(int move) {
  for (int i = BOARD_SIZE - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = current_player;
      return;
    }
  }
}

// Check if the game is over
int check_game_over() {
  // Check for a horizontal win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4] && board[i][4] == board[i][5] && board[i][5] == board[i][6] && board[i][6] == board[i][7]) {
      return current_player == PLAYER_1_COLOR ? GAME_STATE_PLAYER_1_WINS : GAME_STATE_PLAYER_2_WINS;
    }
  }

  // Check for a vertical win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[2][i] == board[3][i] && board[3][i] == board[4][i] && board[4][i] == board[5][i] && board[5][i] == board[6][i] && board[6][i] == board[7][i]) {
      return current_player == PLAYER_1_COLOR ? GAME_STATE_PLAYER_1_WINS : GAME_STATE_PLAYER_2_WINS;
    }
  }

  // Check for a diagonal win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3] && board[3][3] == board[4][4] && board[4][4] == board[5][5] && board[5][5] == board[6][6] && board[6][6] == board[7][7]) {
    return current_player == PLAYER_1_COLOR ? GAME_STATE_PLAYER_1_WINS : GAME_STATE_PLAYER_2_WINS;
  }

  if (board[0][7] != ' ' && board[0][7] == board[1][6] && board[1][6] == board[2][5] && board[2][5] == board[3][4] && board[3][4] == board[4][3] && board[4][3] == board[5][2] && board[5][2] == board[6][1] && board[6][1] == board[7][0]) {
    return current_player == PLAYER_1_COLOR ? GAME_STATE_PLAYER_1_WINS : GAME_STATE_PLAYER_2_WINS;
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return GAME_STATE_DRAW;
  }

  return GAME_STATE_PLAYING;
}

// Play the game
void play_game() {
  init_board();

  while (game_state == GAME_STATE_PLAYING) {
    print_board();

    int move = get_move();
    make_move(move);

    game_state = check_game_over();

    if (game_state == GAME_STATE_PLAYER_1_WINS) {
      printf("Player 1 wins!\n");
    } else if (game_state == GAME_STATE_PLAYER_2_WINS) {
      printf("Player 2 wins!\n");
    } else if (game_state == GAME_STATE_DRAW) {
      printf("Draw!\n");
    }

    current_player = current_player == PLAYER_1_COLOR ? PLAYER_2_COLOR : PLAYER_1_COLOR;
  }
}

int main() {
  srand(time(NULL));

  play_game();

  return 0;
}