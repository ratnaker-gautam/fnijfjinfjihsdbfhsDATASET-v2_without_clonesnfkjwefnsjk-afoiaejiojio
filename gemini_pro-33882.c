//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
  int row;
  int col;
} Position;

typedef struct {
  Position position;
  int is_king;
} Piece;

typedef struct {
  Piece pieces[12];
  int num_pieces;
} Player;

typedef struct {
  Player players[2];
  char board[BOARD_SIZE][BOARD_SIZE];
} Game;

void print_board(Game *game) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      char piece = game->board[i][j];
      if (piece == ' ') {
        printf("  ");
      } else {
        printf("%c ", piece);
      }
    }
    printf("\n");
  }
}

int main() {
  Game game;

  // Initialize the board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game.board[i][j] = ' ';
    }
  }

  // Initialize the players.
  for (int i = 0; i < 2; i++) {
    game.players[i].num_pieces = 12;
    for (int j = 0; j < 12; j++) {
      game.players[i].pieces[j].position.row = i * 5 + j / 4;
      game.players[i].pieces[j].position.col = j % 4 * 2 + i % 2;
      game.board[game.players[i].pieces[j].position.row][game.players[i].pieces[j].position.col] = (i == 0) ? 'b' : 'r';
    }
  }

  // Print the initial board.
  print_board(&game);

  // Get the player's move.
  int player_index = 0;
  while (1) {
    printf("Player %d's turn:\n", player_index + 1);
    printf("Enter the row and column of the piece you want to move (e.g. 1 2): ");
    int row, col;
    scanf("%d %d", &row, &col);

    // Check if the move is valid.
    Position position = {row - 1, col - 1};
    Piece *piece = &game.players[player_index].pieces[0];
    if (game.board[position.row][position.col] != (player_index == 0 ? 'b' : 'r')) {
      printf("Invalid move: There is no piece at that position.\n");
      continue;
    }

    // Check if the piece can move to the desired position.
    int delta_row = position.row - piece->position.row;
    int delta_col = position.col - piece->position.col;
    if (abs(delta_row) != abs(delta_col) || abs(delta_row) != 1) {
      printf("Invalid move: The piece can only move one square diagonally.\n");
      continue;
    }

    // Check if the piece can capture an opponent's piece.
    if (abs(delta_row) == 2) {
      int capture_row = (position.row + piece->position.row) / 2;
      int capture_col = (position.col + piece->position.col) / 2;
      if (game.board[capture_row][capture_col] != (player_index == 0 ? 'r' : 'b')) {
        printf("Invalid move: The piece cannot capture an opponent's piece.\n");
        continue;
      }

      // Remove the captured piece from the board.
      game.board[capture_row][capture_col] = ' ';
    }

    // Move the piece.
    piece->position = position;
    game.board[piece->position.row][piece->position.col] = piece->is_king ? 'B' : 'b';
    game.board[piece->position.row - delta_row][piece->position.col - delta_col] = ' ';

    // Check if the piece has become a king.
    if (piece->position.row == 0 || piece->position.row == BOARD_SIZE - 1) {
      piece->is_king = 1;
    }

    // Print the updated board.
    print_board(&game);

    // Switch to the other player.
    player_index = (player_index + 1) % 2;
  }

  return 0;
}