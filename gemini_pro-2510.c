//GEMINI-pro DATASET v1.0 Category: Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// The game board
char board[HEIGHT][WIDTH];

// The current player
int current_player;

// The number of moves made
int moves;

// The winning player
int winner;

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Check if the game is over
int is_game_over() {
  // Check for a horizontal win
  for (int i = 0; i < HEIGHT; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return 1;
    }
  }

  // Check for a vertical win
  for (int j = 0; j < WIDTH; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return 1;
    }
  }

  // Check for a diagonal win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return 1;
  }

  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return 1;
  }

  // Check for a tie
  if (moves == HEIGHT * WIDTH) {
    return 2;
  }

  // The game is not over yet
  return 0;
}

// Get the next move from the current player
int get_move() {
  int move;
  while (1) {
    printf("Player %d, enter your move (1-9): ", current_player);
    scanf("%d", &move);
    if (move >= 1 && move <= 9 && board[(move - 1) / WIDTH][(move - 1) % WIDTH] == ' ') {
      return move;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
}

// Make a move on the game board
void make_move(int move) {
  board[(move - 1) / WIDTH][(move - 1) % WIDTH] = current_player == 1 ? 'X' : 'O';
  moves++;
}

// Switch the current player
void switch_player() {
  current_player = current_player == 1 ? 2 : 1;
}

// Play the game
void play_game() {
  init_board();
  current_player = 1;
  moves = 0;

  while (1) {
    print_board();
    int move = get_move();
    make_move(move);
    int game_over = is_game_over();
    if (game_over == 1) {
      print_board();
      printf("Player %d wins!\n", current_player);
      winner = current_player;
      break;
    } else if (game_over == 2) {
      print_board();
      printf("Tie game!\n");
      break;
    }
    switch_player();
  }
}

int main() {
  srand(time(NULL));
  play_game();
  return 0;
}