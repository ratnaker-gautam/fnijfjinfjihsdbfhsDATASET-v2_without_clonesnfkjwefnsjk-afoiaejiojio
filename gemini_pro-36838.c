//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board size
#define SIZE 3

// Player types
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Board state
char board[SIZE][SIZE];

// Current player
char current_player;

// Game status
int game_status; // 0: ongoing, 1: X wins, 2: O wins, 3: tie

// Function to initialize the board
void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the board
void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to check if the game is over
int check_game_over() {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_X ? 1 : 2;
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == PLAYER_X ? 1 : 2;
    }
  }

  // Check diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_X ? 1 : 2;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_X ? 1 : 2;
  }

  // Check tie
  int tie = 1;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == ' ') {
        tie = 0;
      }
    }
  }
  if (tie) {
    return 3;
  }

  // Ongoing game
  return 0;
}

// Function to get the AI move
int get_ai_move() {
  // Generate a random move
  int move = rand() % (SIZE * SIZE);

  // Check if the move is valid
  while (board[move / SIZE][move % SIZE] != ' ') {
    move = rand() % (SIZE * SIZE);
  }

  return move;
}

// Function to play the game
void play_game() {
  // Initialize the board
  init_board();

  // Set the current player
  current_player = PLAYER_X;

  // Game loop
  while (game_status == 0) {
    // Print the board
    print_board();

    // Get the player move
    int move;
    if (current_player == PLAYER_X) {
      printf("Enter your move (1-9): ");
      scanf("%d", &move);
      move--; // Convert to 0-based index
    } else {
      move = get_ai_move();
    }

    // Check if the move is valid
    while (board[move / SIZE][move % SIZE] != ' ') {
      printf("Invalid move. Enter another move: ");
      if (current_player == PLAYER_X) {
        scanf("%d", &move);
        move--; // Convert to 0-based index
      } else {
        move = get_ai_move();
      }
    }

    // Update the board
    board[move / SIZE][move % SIZE] = current_player;

    // Check the game status
    game_status = check_game_over();

    // Change the current player
    current_player = current_player == PLAYER_X ? PLAYER_O : PLAYER_X;
  }

  // Print the result
  print_board();

  if (game_status == 1) {
    printf("X wins!\n");
  } else if (game_status == 2) {
    printf("O wins!\n");
  } else {
    printf("Tie!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}