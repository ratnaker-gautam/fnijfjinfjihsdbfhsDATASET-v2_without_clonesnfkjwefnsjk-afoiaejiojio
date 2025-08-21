//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: post-apocalyptic
// Rusting Chexers: A Post-Apocalyptic Checkers Game

#include <stdio.h>
#include <stdlib.h>

// Board dimensions
#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

// Player types
#define PLAYER1 'R'
#define PLAYER2 'B'

// Board representation
char board[BOARD_WIDTH][BOARD_HEIGHT];

// Initialize the board with pieces
void initialize_board() {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      // Place pieces in the bottom 3 rows for PLAYER1 and top 3 rows for PLAYER2
      if ((i < 3 && j % 2 == 0) || (i >= BOARD_HEIGHT - 3 && j % 2 == 1)) {
        board[i][j] = PLAYER1;
      } else if ((i >= BOARD_HEIGHT - 3 && j % 2 == 0) || (i < 3 && j % 2 == 1)) {
        board[i][j] = PLAYER2;
      } else {
        board[i][j] = ' ';
      }
    }
  }
}

// Print the board
void print_board() {
  printf(" |");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("%2d ", i + 1);
  }
  printf("\n---+---------------------\n");
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    printf("%2d|", i + 1);
    for (int j = 0; j < BOARD_WIDTH; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if a move is valid
int is_valid_move(int player, int src_x, int src_y, int dst_x, int dst_y) {
  // Check if the source square is within the board
  if (src_x < 0 || src_x >= BOARD_WIDTH || src_y < 0 || src_y >= BOARD_HEIGHT) {
    return 0;
  }
  // Check if the destination square is within the board
  if (dst_x < 0 || dst_x >= BOARD_WIDTH || dst_y < 0 || dst_y >= BOARD_HEIGHT) {
    return 0;
  }
  // Check if the source square has a piece of the current player
  if (board[src_y][src_x] != player) {
    return 0;
  }
  // Check if the destination square is empty
  if (board[dst_y][dst_x] != ' ') {
    return 0;
  }
  // Check if the move is diagonal
  if (abs(dst_x - src_x) != abs(dst_y - src_y)) {
    return 0;
  }
  // Check if the move is one square forward for regular pieces
  if (!isupper(player) && abs(dst_y - src_y) != 1) {
    return 0;
  }
  // Check if there is an opponent piece that can be captured
  if (abs(dst_y - src_y) == 2 && abs(dst_x - src_x) == 2) {
    int mid_x = (src_x + dst_x) / 2;
    int mid_y = (src_y + dst_y) / 2;
    if (board[mid_y][mid_x] != player) {
      return 1;
    }
  }
  return 0;
}

// Make a move
void make_move(int player, int src_x, int src_y, int dst_x, int dst_y) {
  board[dst_y][dst_x] = board[src_y][src_x];
  board[src_y][src_x] = ' ';

  // Check if a piece was captured and remove it from the board
  int mid_x = (src_x + dst_x) / 2;
  int mid_y = (src_y + dst_y) / 2;
  if (abs(dst_y - src_y) == 2 && abs(dst_x - src_x) == 2) {
    if (board[mid_y][mid_x] != player) {
      board[mid_y][mid_x] = ' ';
    }
  }

  // Check if a regular piece reached the opposite side and promote it to a king
  if (!isupper(player) && (dst_y == 0 || dst_y == 7)) {
    board[dst_y][dst_x] = toupper(player);
  }
}

// Get the winner
char get_winner() {
  int player1_count = 0;
  int player2_count = 0;
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      if (board[i][j] == PLAYER1) {
        player1_count++;
      } else if (board[i][j] == PLAYER2) {
        player2_count++;
      }
    }
  }
  if (player1_count == 0) {
    return PLAYER2;
  } else if (player2_count == 0) {
    return PLAYER1;
  } else {
    return ' ';
  }
}

// Play the game
int main() {
  int player = PLAYER1;
  int src_x, src_y, dst_x, dst_y;

  initialize_board();
  print_board();

  while (1) {
    printf("Player %c's turn: ", player);

    // Get the source and destination coordinates from the player
    scanf("%d %d %d %d", &src_x, &src_y, &dst_x, &dst_y);

    // Check if the move is valid
    if (is_valid_move(player, src_x - 1, src_y - 1, dst_x - 1, dst_y - 1)) {
      // Make the move
      make_move(player, src_x - 1, src_y - 1, dst_x - 1, dst_y - 1);

      // Print the updated board
      print_board();

      // Check if there is a winner
      char winner = get_winner();
      if (winner != ' ') {
        printf("Player %c wins!\n", winner);
        break;
      }

      // Switch the player
      player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    } else {
      printf("Invalid move!\n");
    }
  }

  return 0;
}