//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 3

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game state
#define GAME_STATE_IN_PROGRESS 0
#define GAME_STATE_PLAYER_X_WINS 1
#define GAME_STATE_PLAYER_O_WINS 2
#define GAME_STATE_DRAW 3

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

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
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Get the player's move
int get_player_move() {
  int move;
  printf("Enter your move (1-9): ");
  scanf("%d", &move);
  return move;
}

// Place the player's symbol on the board
void place_symbol(int move, char symbol) {
  int row = (move - 1) / BOARD_SIZE;
  int col = (move - 1) % BOARD_SIZE;
  board[row][col] = symbol;
}

// Check if the game is over
int check_game_over() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
    }
  }

  // Check for diagonal wins
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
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

  // The game is still in progress
  return GAME_STATE_IN_PROGRESS;
}

// Get the AI's move
int get_ai_move() {
  // Check if the AI can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        place_symbol(i * BOARD_SIZE + j + 1, PLAYER_O);
        if (check_game_over() == GAME_STATE_PLAYER_O_WINS) {
          return i * BOARD_SIZE + j + 1;
        }
        place_symbol(i * BOARD_SIZE + j + 1, ' ');
      }
    }
  }

  // Check if the player can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        place_symbol(i * BOARD_SIZE + j + 1, PLAYER_X);
        if (check_game_over() == GAME_STATE_PLAYER_X_WINS) {
          return i * BOARD_SIZE + j + 1;
        }
        place_symbol(i * BOARD_SIZE + j + 1, ' ');
      }
    }
  }

  // Place the AI's symbol in the center of the board if it is empty
  if (board[1][1] == ' ') {
    return 5;
  }

  // Place the AI's symbol in a corner if it is empty
  for (int i = 0; i < BOARD_SIZE; i += 2) {
    for (int j = 0; j < BOARD_SIZE; j += 2) {
      if (board[i][j] == ' ') {
        return i * BOARD_SIZE + j + 1;
      }
    }
  }

  // Place the AI's symbol in a side if it is empty
  for (int i = 0; i < BOARD_SIZE; i += 2) {
    for (int j = 1; j < BOARD_SIZE; j += 2) {
      if (board[i][j] == ' ') {
        return i * BOARD_SIZE + j + 1;
      }
    }
  }

  // Return a random move
  while (1) {
    int move = rand() % 9 + 1;
    if (board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] == ' ') {
      return move;
    }
  }
}

// Play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Get the player's first move
  int move = get_player_move();

  // Place the player's symbol on the board
  place_symbol(move, PLAYER_X);

  // Play the game until it is over
  while (check_game_over() == GAME_STATE_IN_PROGRESS) {
    // Get the AI's move
    move = get_ai_move();

    // Place the AI's symbol on the board
    place_symbol(move, PLAYER_O);

    // Print the game board
    print_board();

    // Get the player's next move
    move = get_player_move();

    // Place the player's symbol on the board
    place_symbol(move, PLAYER_X);
  }

  // Print the final game board
  print_board();

  // Check the game state and print the winner
  int game_state = check_game_over();
  if (game_state == GAME_STATE_PLAYER_X_WINS) {
    printf("Player X wins!\n");
  } else if (game_state == GAME_STATE_PLAYER_O_WINS) {
    printf("Player O wins!\n");
  } else if (game_state == GAME_STATE_DRAW) {
    printf("Draw!\n");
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