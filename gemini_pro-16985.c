//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3

// The game board
char board[BOARD_SIZE][BOARD_SIZE];

// The current player
char current_player;

// The winner of the game
char winner;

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
}

// Get the current player
char get_current_player() {
  return current_player;
}

// Set the current player
void set_current_player(char player) {
  current_player = player;
}

// Get the winner of the game
char get_winner() {
  return winner;
}

// Set the winner of the game
void set_winner(char player) {
  winner = player;
}

// Check if the game is over
bool is_game_over() {
  // Check if there is a winner
  if (winner != ' ') {
    return true;
  }

  // Check if the board is full
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return false;
      }
    }
  }

  // The game is over, but there is no winner
  return true;
}

// Get the best move for the AI
int get_best_move() {
  // Create an array to store the scores for each possible move
  int scores[BOARD_SIZE * BOARD_SIZE];

  // Loop through each possible move
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    // Get the row and column of the move
    int row = i / BOARD_SIZE;
    int col = i % BOARD_SIZE;

    // Check if the move is valid
    if (board[row][col] != ' ') {
      scores[i] = -1;
      continue;
    }

    // Make the move
    board[row][col] = get_current_player();

    // Check if the move wins the game
    if (is_game_over()) {
      scores[i] = 10;
    } else {
      // Get the score for the opponent's best move
      int opponent_score = get_best_move();

      // If the opponent's best move wins the game, then this move is bad
      if (opponent_score == 10) {
        scores[i] = -1;
      } else {
        // The score for this move is the negative of the opponent's best move score
        scores[i] = -opponent_score;
      }
    }

    // Undo the move
    board[row][col] = ' ';
  }

  // Find the move with the highest score
  int best_move = -1;
  int best_score = -1000;
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (scores[i] > best_score) {
      best_move = i;
      best_score = scores[i];
    }
  }

  return best_move;
}

// Make a move
void make_move(int move) {
  // Get the row and column of the move
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;

  // Make the move
  board[row][col] = get_current_player();

  // Check if the move wins the game
  if (is_game_over()) {
    set_winner(get_current_player());
  }

  // Switch the current player
  if (get_current_player() == 'X') {
    set_current_player('O');
  } else {
    set_current_player('X');
  }
}

// Play the game
void play_game() {
  // Initialize the game
  init_board();
  set_current_player('X');
  set_winner(' ');

  // Loop until the game is over
  while (!is_game_over()) {
    // Print the game board
    print_board();

    // Get the player's move
    int move;
    if (get_current_player() == 'X') {
      printf("Enter your move (1-9): ");
      scanf("%d", &move);
    } else {
      move = get_best_move();
    }

    // Make the move
    make_move(move - 1);
  }

  // Print the game board
  print_board();

  // Print the winner
  if (get_winner() == 'X') {
    printf("Player X wins!\n");
  } else if (get_winner() == 'O') {
    printf("Player O wins!\n");
  } else {
    printf("Tie game!\n");
  }
}

int main() {
  // Play the game
  play_game();

  return 0;
}