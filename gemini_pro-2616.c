//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The game board
char board[BOARD_SIZE][BOARD_SIZE];

// The player's symbol
char player_symbol;

// The computer's symbol
char computer_symbol;

// The current player
char current_player;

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

// Get the player's symbol
void get_player_symbol() {
  printf("Choose your symbol (X or O): ");
  scanf(" %c", &player_symbol);
  if (player_symbol == 'X') {
    computer_symbol = 'O';
  } else if (player_symbol == 'O') {
    computer_symbol = 'X';
  } else {
    printf("Invalid symbol. Please choose X or O.\n");
    get_player_symbol();
  }
}

// Get the current player
char get_current_player() {
  if (current_player == player_symbol) {
    return 'Player';
  } else if (current_player == computer_symbol) {
    return 'Computer';
  } else {
    return 'Error';
  }
}

// Check if the game is over
int is_game_over() {
  // Check for a win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] ==
        board[i][2]) {
      return 1;
    }
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] ==
        board[2][i]) {
      return 1;
    }
  }
  // Check for a diagonal win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] ==
      board[2][2]) {
    return 1;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] ==
      board[2][0]) {
    return 1;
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
    return 2;
  }
  // The game is not over
  return 0;
}

// Get the player's move
void get_player_move() {
  int row, col;
  printf("Enter your move (row, col): ");
  scanf(" %d %d", &row, &col);
  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
    printf("Invalid move. Please enter a valid row and column.\n");
    get_player_move();
  } else if (board[row][col] != ' ') {
    printf("Cell already occupied. Please enter a valid move.\n");
    get_player_move();
  } else {
    board[row][col] = player_symbol;
    current_player = computer_symbol;
  }
}

// Get the computer's move
void get_computer_move() {
  // Check for a winning move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        if (is_game_over() == 1) {
          return;
        }
        board[i][j] = ' ';
      }
    }
  }
  // Check for a blocking move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = player_symbol;
        if (is_game_over() == 1) {
          board[i][j] = computer_symbol;
          return;
        }
        board[i][j] = ' ';
      }
    }
  }
  // Play the center if it is free
  if (board[1][1] == ' ') {
    board[1][1] = computer_symbol;
    return;
  }
  // Play a corner if it is free
  for (int i = 0; i < BOARD_SIZE; i += 2) {
    for (int j = 0; j < BOARD_SIZE; j += 2) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        return;
      }
    }
  }
  // Play an edge if it is free
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computer_symbol;
        return;
      }
    }
  }
}

// Play the game
void play_game() {
  init_board();
  get_player_symbol();
  current_player = player_symbol;
  while (is_game_over() == 0) {
    if (current_player == player_symbol) {
      get_player_move();
    } else if (current_player == computer_symbol) {
      get_computer_move();
    }
    print_board();
  }
  int result = is_game_over();
  if (result == 1) {
    printf("%s wins!\n", get_current_player());
  } else if (result == 2) {
    printf("Tie game!\n");
  }
}

int main() {
  play_game();
  return 0;
}