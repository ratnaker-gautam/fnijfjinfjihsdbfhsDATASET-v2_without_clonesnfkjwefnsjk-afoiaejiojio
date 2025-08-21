//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 10
#define HEIGHT 10
#define NUM_MINES 10

// Structure to represent a cell in the game board
typedef struct {
  int value;  // Value of the cell (0 for empty, 1-8 for adjacent mines)
  int visible;  // Whether the cell is visible to the player
} Cell;

// Structure to represent the game board
typedef struct {
  Cell cells[WIDTH][HEIGHT];
  int mines_remaining;  // Number of mines remaining on the board
} GameBoard;

// Function to initialize the game board
void init_game_board(GameBoard *board) {
  int i, j;
  // Set all cells to empty and not visible
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      board->cells[i][j].value = 0;
      board->cells[i][j].visible = 0;
    }
  }

  // Place the mines randomly on the board
  srand(time(NULL));
  for (i = 0; i < NUM_MINES; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    board->cells[x][y].value = -1;
    board->mines_remaining++;

    // Increment the value of adjacent cells
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
          if (board->cells[x + dx][y + dy].value != -1) {
            board->cells[x + dx][y + dy].value++;
          }
        }
      }
    }
  }
}

// Function to print the game board
void print_game_board(GameBoard *board) {
  int i, j;
  printf("  ");
  for (i = 0; i < WIDTH; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (i = 0; i < HEIGHT; i++) {
    printf("%d ", i);
    for (j = 0; j < WIDTH; j++) {
      if (board->cells[j][i].visible) {
        if (board->cells[j][i].value == -1) {
          printf("* ");
        } else {
          printf("%d ", board->cells[j][i].value);
        }
      } else {
        printf("# ");
      }
    }
    printf("\n");
  }
}

// Function to check if the game is over
int is_game_over(GameBoard *board) {
  return board->mines_remaining == 0 || has_lost(board);
}

// Function to check if the player has lost
int has_lost(GameBoard *board) {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (board->cells[i][j].visible && board->cells[i][j].value == -1) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to handle a player's move
void make_move(GameBoard *board, int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    printf("Invalid move\n");
    return;
  }

  // If the cell is already visible, do nothing
  if (board->cells[x][y].visible) {
    return;
  }

  // If the cell is a mine, reveal all mines and end the game
  if (board->cells[x][y].value == -1) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
      for (j = 0; j < HEIGHT; j++) {
        board->cells[i][j].visible = 1;
      }
    }
    printf("You lose!\n");
    return;
  }

  // Reveal the cell
  board->cells[x][y].visible = 1;

  // If the cell is empty, recursively reveal all adjacent empty cells
  if (board->cells[x][y].value == 0) {
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
          make_move(board, x + dx, y + dy);
        }
      }
    }
  }
}

int main() {
  // Initialize the game board
  GameBoard board;
  init_game_board(&board);

  // Print the game board
  print_game_board(&board);

  // Get player input until the game is over
  while (!is_game_over(&board)) {
    int x, y;
    printf("Enter your move (x, y): ");
    scanf("%d %d", &x, &y);
    make_move(&board, x, y);
    print_game_board(&board);
  }

  // Print the final result
  if (has_lost(&board)) {
    printf("You lose!\n");
  } else {
    printf("You win!\n");
  }

  return 0;
}