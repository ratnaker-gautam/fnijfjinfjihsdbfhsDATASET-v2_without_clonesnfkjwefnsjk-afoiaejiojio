//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point position;
  int color;
} Piece;

typedef struct {
  Piece pieces[NUM_PIECES];
  int turn;
} GameState;

void print_board(GameState* game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece* piece = &game->pieces[i * BOARD_SIZE + j];
      if (piece->color == 0) {
        printf(" ");
      } else if (piece->color == 1) {
        printf("X");
      } else if (piece->color == 2) {
        printf("O");
      }
    }
    printf("\n");
  }
}

int is_valid_move(GameState* game, Point* move) {
  if (move->x < 0 || move->x >= BOARD_SIZE || move->y < 0 || move->y >= BOARD_SIZE) {
    return 0;
  }

  Piece* piece = &game->pieces[move->x * BOARD_SIZE + move->y];
  if (piece->color != 0) {
    return 0;
  }

  return 1;
}

void make_move(GameState* game, Point* move) {
  Piece* piece = &game->pieces[move->x * BOARD_SIZE + move->y];
  piece->color = game->turn;
  game->turn = 3 - game->turn;
}

int has_won(GameState* game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Piece* piece = &game->pieces[i * BOARD_SIZE + j];
      if (piece->color == 0) {
        continue;
      }

      int count = 1;

      // Check horizontal
      for (int k = j + 1; k < BOARD_SIZE; k++) {
        Piece* next_piece = &game->pieces[i * BOARD_SIZE + k];
        if (next_piece->color == piece->color) {
          count++;
        } else {
          break;
        }
      }

      // Check vertical
      for (int k = i + 1; k < BOARD_SIZE; k++) {
        Piece* next_piece = &game->pieces[k * BOARD_SIZE + j];
        if (next_piece->color == piece->color) {
          count++;
        } else {
          break;
        }
      }

      // Check diagonal (top-left to bottom-right)
      for (int k = i + 1, l = j + 1; k < BOARD_SIZE && l < BOARD_SIZE; k++, l++) {
        Piece* next_piece = &game->pieces[k * BOARD_SIZE + l];
        if (next_piece->color == piece->color) {
          count++;
        } else {
          break;
        }
      }

      // Check diagonal (bottom-left to top-right)
      for (int k = i - 1, l = j + 1; k >= 0 && l < BOARD_SIZE; k--, l++) {
        Piece* next_piece = &game->pieces[k * BOARD_SIZE + l];
        if (next_piece->color == piece->color) {
          count++;
        } else {
          break;
        }
      }

      if (count >= 5) {
        return 1;
      }
    }
  }

  return 0;
}

int main() {
  srand(time(NULL));

  GameState game;

  // Initialize the board
  for (int i = 0; i < NUM_PIECES; i++) {
    game.pieces[i].color = 0;
  }

  // Randomly place the pieces
  for (int i = 0; i < NUM_PIECES; i++) {
    Point move;
    do {
      move.x = rand() % BOARD_SIZE;
      move.y = rand() % BOARD_SIZE;
    } while (!is_valid_move(&game, &move));
    make_move(&game, &move);
  }

  // Set the starting turn
  game.turn = 1;

  // Game loop
  while (!has_won(&game)) {
    // Print the board
    print_board(&game);

    // Get the player's move
    Point move;
    printf("Player %d's turn: ", game.turn);
    scanf("%d %d", &move.x, &move.y);

    // Validate the move
    while (!is_valid_move(&game, &move)) {
      printf("Invalid move. Please try again: ");
      scanf("%d %d", &move.x, &move.y);
    }

    // Make the move
    make_move(&game, &move);

    // Switch turns
    game.turn = 3 - game.turn;
  }

  // Print the board
  print_board(&game);

  // Announce the winner
  if (game.turn == 1) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }

  return 0;
}