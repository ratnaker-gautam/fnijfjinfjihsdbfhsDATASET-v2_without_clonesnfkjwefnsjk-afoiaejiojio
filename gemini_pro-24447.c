//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player symbols
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_ONE_WIN 1
#define GAME_STATE_PLAYER_TWO_WIN 2
#define GAME_STATE_TIE 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
char current_player = PLAYER_ONE;

// Define the game state
int game_state = GAME_STATE_PLAYING;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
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

// Function to get the player's move
int get_move() {
  int move;
  printf("Enter your move (%d-%d): ", 1, BOARD_SIZE);
  scanf("%d", &move);
  return move - 1;
}

// Function to make a move
void make_move(int move) {
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;

  if (board[row][col] == ' ') {
    board[row][col] = current_player;
  } else {
    printf("Invalid move. Try again.\n");
  }
}

// Function to check if the game is over
int check_game_over() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' &&
        board[i][0] == board[i][1] &&
        board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' &&
        board[0][i] == board[1][i] &&
        board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for diagonal wins
  if (board[0][0] != ' ' &&
      board[0][0] == board[1][1] &&
      board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
  }

  if (board[0][2] != ' ' &&
      board[0][2] == board[1][1] &&
      board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
  }

  // Check for a tie
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return GAME_STATE_TIE;
  }

  return GAME_STATE_PLAYING;
}

// Function to play the game
void play_game() {
  initialize_board();

  while (game_state == GAME_STATE_PLAYING) {
    print_board();

    int move = get_move();
    make_move(move);

    game_state = check_game_over();

    if (game_state == GAME_STATE_PLAYER_ONE_WIN) {
      printf("Player One wins!\n");
    } else if (game_state == GAME_STATE_PLAYER_TWO_WIN) {
      printf("Player Two wins!\n");
    } else if (game_state == GAME_STATE_TIE) {
      printf("Tie game!\n");
    }

    current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
  }
}

int main() {
  srand(time(NULL));

  play_game();

  return 0;
}