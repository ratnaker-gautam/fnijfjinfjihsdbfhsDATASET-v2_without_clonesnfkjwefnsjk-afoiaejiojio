//Code Llama-13B DATASET v1.0 Category: Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
  int row;
  int col;
} Position;

typedef struct {
  char symbol;
  Position position;
} GamePiece;

void print_game_board(GamePiece game_board[MAX_ROWS][MAX_COLS]) {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      printf("%c ", game_board[i][j].symbol);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  GamePiece game_board[MAX_ROWS][MAX_COLS];

  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      game_board[i][j].symbol = ' ';
      game_board[i][j].position.row = i;
      game_board[i][j].position.col = j;
    }
  }

  int player1_pieces = 0;
  int player2_pieces = 0;
  int current_player = 1;

  while (player1_pieces < 5 && player2_pieces < 5) {
    Position position;
    position.row = rand() % MAX_ROWS;
    position.col = rand() % MAX_COLS;

    if (game_board[position.row][position.col].symbol == ' ') {
      if (current_player == 1) {
        game_board[position.row][position.col].symbol = 'X';
        player1_pieces++;
      } else {
        game_board[position.row][position.col].symbol = 'O';
        player2_pieces++;
      }

      current_player = (current_player == 1) ? 2 : 1;
    }

    print_game_board(game_board);
  }

  if (player1_pieces > player2_pieces) {
    printf("Player 1 wins!\n");
  } else if (player2_pieces > player1_pieces) {
    printf("Player 2 wins!\n");
  } else {
    printf("It's a tie!\n");
  }

  return 0;
}