//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// The game board.
char board[8][8];

// The player's pieces.
char player1_pieces[12];
char player2_pieces[12];

// The player's turns.
int player1_turn;
int player2_turn;

// The game's state.
int game_state;

// Initializes the game.
void initialize_game() {
  // Set the game board.
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      board[i][j] = '-';
    }
  }

  // Set the player's pieces.
  for (int i = 0; i < 12; i++) {
    player1_pieces[i] = 'p';
    player2_pieces[i] = 'P';
  }

  // Set the player's turns.
  player1_turn = 1;
  player2_turn = 0;

  // Set the game's state.
  game_state = 0;
}

// Prints the game board.
void print_board() {
  printf("  a b c d e f g h\n");
  printf("8 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[0][i]);
  }
  printf("\n7 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[1][i]);
  }
  printf("\n6 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[2][i]);
  }
  printf("\n5 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[3][i]);
  }
  printf("\n4 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[4][i]);
  }
  printf("\n3 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[5][i]);
  }
  printf("\n2 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[6][i]);
  }
  printf("\n1 ");
  for (int i = 0; i < 8; i++) {
    printf("%c ", board[7][i]);
  }
  printf("\n  a b c d e f g h\n");
}

// Gets the player's input.
void get_input() {
  char input[3];
  printf("Enter your move (e.g. a2 b3): ");
  scanf("%s", input);

  // Convert the input to coordinates.
  int x1 = input[0] - 'a';
  int y1 = 8 - (input[1] - '0');
  int x2 = input[2] - 'a';
  int y2 = 8 - (input[3] - '0');

  // Check if the input is valid.
  if (x1 < 0 || x1 > 7 || y1 < 0 || y1 > 7 || x2 < 0 || x2 > 7 || y2 < 0 || y2 > 7) {
    printf("Invalid input.\n");
    get_input();
    return;
  }

  // Check if the player is trying to move their own piece.
  if (player1_turn && board[y1][x1] != 'p') {
    printf("You can only move your own pieces.\n");
    get_input();
    return;
  }

  if (player2_turn && board[y1][x1] != 'P') {
    printf("You can only move your own pieces.\n");
    get_input();
    return;
  }

  // Check if the player is trying to move to an invalid square.
  if (board[y2][x2] != '-') {
    printf("You can only move to empty squares.\n");
    get_input();
    return;
  }

  // Check if the player is trying to make a diagonal move.
  if (x1 != x2 && y1 != y2) {
    printf("You can only move diagonally.\n");
    get_input();
    return;
  }

  // Check if the player is trying to make a backward move.
  if (player1_turn && y2 > y1) {
    printf("You can only move forward.\n");
    get_input();
    return;
  }

  if (player2_turn && y2 < y1) {
    printf("You can only move forward.\n");
    get_input();
    return;
  }

  // Check if the player is trying to make a jump move.
  if (abs(x1 - x2) > 1) {
    // Check if there is an opponent's piece in the middle.
    if (board[y1 + (y2 - y1) / 2][x1 + (x2 - x1) / 2] != 'P' && board[y1 + (y2 - y1) / 2][x1 + (x2 - x1) / 2] != 'p') {
      printf("You can only jump over opponent's pieces.\n");
      get_input();
      return;
    }
  }

  // Move the piece.
  board[y1][x1] = '-';
  board[y2][x2] = player1_turn ? 'p' : 'P';

  // Check if the player has won.
  int player1_pieces_left = 0;
  int player2_pieces_left = 0;
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (board[i][j] == 'p') {
        player1_pieces_left++;
      } else if (board[i][j] == 'P') {
        player2_pieces_left++;
      }
    }
  }

  if (player1_pieces_left == 0) {
    game_state = 2;
  } else if (player2_pieces_left == 0) {
    game_state = 1;
  }

  // Switch the player's turns.
  player1_turn = !player1_turn;
  player2_turn = !player2_turn;
}

// The main game loop.
void game_loop() {
  while (game_state == 0) {
    print_board();
    get_input();
  }
}

// The main function.
int main() {
  initialize_game();
  game_loop();

  if (game_state == 1) {
    printf("Player 1 wins!\n");
  } else if (game_state == 2) {
    printf("Player 2 wins!\n");
  }

  return 0;
}