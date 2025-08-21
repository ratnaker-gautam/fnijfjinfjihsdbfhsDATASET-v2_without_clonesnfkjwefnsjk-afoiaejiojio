//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER_ONE_WINS 1
#define PLAYER_TWO_WINS 2
#define DRAW 3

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
int get_move(char player) {
  int move;

  while (1) {
    printf("Player %c, enter your move: ", player);
    scanf("%d", &move);

    if (move < 1 || move > BOARD_SIZE) {
      printf("Invalid move. Please enter a number between 1 and %d.\n", BOARD_SIZE);
    } else if (board[move - 1][0] != ' ') {
      printf("That column is full. Please choose another column.\n");
    } else {
      break;
    }
  }

  return move - 1;
}

// Function to drop the player's piece into the board
void drop_piece(int move, char player) {
  for (int i = BOARD_SIZE - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = player;
      break;
    }
  }
}

// Function to check if the game is over
int check_game_over() {
  // Check for a horizontal win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
    }
  }

  // Check for a vertical win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
    }
  }

  // Check for a diagonal win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
  }

  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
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
    return DRAW;
  }

  // The game is still in progress
  return GAME_IN_PROGRESS;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Get the first player's move
  int move = get_move(PLAYER_ONE);

  // Drop the player's piece into the board
  drop_piece(move, PLAYER_ONE);

  // Print the game board
  print_board();

  // Check if the game is over
  int game_over = check_game_over();

  // While the game is not over, continue playing
  while (game_over == GAME_IN_PROGRESS) {
    // Get the second player's move
    move = get_move(PLAYER_TWO);

    // Drop the player's piece into the board
    drop_piece(move, PLAYER_TWO);

    // Print the game board
    print_board();

    // Check if the game is over
    game_over = check_game_over();
  }

  // Print the game over message
  if (game_over == PLAYER_ONE_WINS) {
    printf("Player One wins!\n");
  } else if (game_over == PLAYER_TWO_WINS) {
    printf("Player Two wins!\n");
  } else {
    printf("Draw!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}