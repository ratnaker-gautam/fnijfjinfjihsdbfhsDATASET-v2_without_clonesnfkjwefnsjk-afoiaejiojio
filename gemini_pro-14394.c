//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BOARD_SIZE      8
#define NUM_PIECES      16
#define NUM_SQUARES     (BOARD_SIZE * BOARD_SIZE)
#define WHITE           0
#define BLACK           1
#define PAWN            0
#define KNIGHT          1
#define BISHOP          2
#define ROOK            3
#define QUEEN           4
#define KING            5

typedef struct {
  uint8_t piece;
  uint8_t color;
  uint8_t x;
  uint8_t y;
} piece_t;

typedef struct {
  piece_t board[NUM_SQUARES];
  uint8_t turn;
  uint8_t castling_rights;
  uint8_t en_passant;
  uint8_t halfmove_clock;
  uint8_t fullmove_number;
} game_state_t;

void init_game_state(game_state_t *state) {
  memset(state, 0, sizeof(game_state_t));
  state->turn = WHITE;
  state->castling_rights = 0xf;
  state->en_passant = 0xff;

  // Place the pieces on the board
  for (uint8_t i = 0; i < BOARD_SIZE; i++) {
    state->board[i] = (piece_t){PAWN, WHITE, i, 1};
    state->board[i + NUM_SQUARES - 8] = (piece_t){PAWN, BLACK, i, 6};
  }

  state->board[0] = (piece_t){ROOK, WHITE, 0, 0};
  state->board[1] = (piece_t){KNIGHT, WHITE, 1, 0};
  state->board[2] = (piece_t){BISHOP, WHITE, 2, 0};
  state->board[3] = (piece_t){QUEEN, WHITE, 3, 0};
  state->board[4] = (piece_t){KING, WHITE, 4, 0};
  state->board[5] = (piece_t){BISHOP, WHITE, 5, 0};
  state->board[6] = (piece_t){KNIGHT, WHITE, 6, 0};
  state->board[7] = (piece_t){ROOK, WHITE, 7, 0};

  state->board[NUM_SQUARES - 8] = (piece_t){ROOK, BLACK, 0, 7};
  state->board[NUM_SQUARES - 7] = (piece_t){KNIGHT, BLACK, 1, 7};
  state->board[NUM_SQUARES - 6] = (piece_t){BISHOP, BLACK, 2, 7};
  state->board[NUM_SQUARES - 5] = (piece_t){QUEEN, BLACK, 3, 7};
  state->board[NUM_SQUARES - 4] = (piece_t){KING, BLACK, 4, 7};
  state->board[NUM_SQUARES - 3] = (piece_t){BISHOP, BLACK, 5, 7};
  state->board[NUM_SQUARES - 2] = (piece_t){KNIGHT, BLACK, 6, 7};
  state->board[NUM_SQUARES - 1] = (piece_t){ROOK, BLACK, 7, 7};
}

void print_game_state(game_state_t *state) {
  printf("  a b c d e f g h\n");
  for (uint8_t y = 0; y < BOARD_SIZE; y++) {
    printf("%u ", BOARD_SIZE - y);
    for (uint8_t x = 0; x < BOARD_SIZE; x++) {
      piece_t piece = state->board[y * BOARD_SIZE + x];
      char c = ' ';
      switch (piece.piece) {
        case PAWN:   c = 'p'; break;
        case KNIGHT: c = 'n'; break;
        case BISHOP: c = 'b'; break;
        case ROOK:   c = 'r'; break;
        case QUEEN:  c = 'q'; break;
        case KING:   c = 'k'; break;
      }
      if (piece.color == WHITE) {
        c = toupper(c);
      }
      printf("%c ", c);
    }
    printf("\n");
  }
  printf("  a b c d e f g h\n");
}

int main() {
  game_state_t state;
  init_game_state(&state);
  print_game_state(&state);
  return 0;
}