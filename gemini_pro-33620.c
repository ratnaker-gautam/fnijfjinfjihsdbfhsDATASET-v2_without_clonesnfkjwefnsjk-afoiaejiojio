//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of players and the size of the game board
#define MAX_PLAYERS 4
#define BOARD_SIZE 10

// Define the different types of cells on the game board
typedef enum {
  CELL_EMPTY,
  CELL_PLAYER1,
  CELL_PLAYER2,
  CELL_PLAYER3,
  CELL_PLAYER4
} cell_type;

// Define the structure of a player
typedef struct {
  int id;
  int score;
  int x;
  int y;
} player;

// Define the structure of the game board
typedef struct {
  cell_type cells[BOARD_SIZE][BOARD_SIZE];
} game_board;

// Define the function to initialize the game board
void initialize_game_board(game_board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->cells[i][j] = CELL_EMPTY;
    }
  }
}

// Define the function to print the game board
void print_game_board(game_board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board->cells[i][j]) {
        case CELL_EMPTY:
          printf(" . ");
          break;
        case CELL_PLAYER1:
          printf(" P1 ");
          break;
        case CELL_PLAYER2:
          printf(" P2 ");
          break;
        case CELL_PLAYER3:
          printf(" P3 ");
          break;
        case CELL_PLAYER4:
          printf(" P4 ");
          break;
      }
    }
    printf("\n");
  }
}

// Define the function to move a player
void move_player(game_board *board, player *player, int dx, int dy) {
  // Check if the move is valid
  if (player->x + dx < 0 || player->x + dx >= BOARD_SIZE || player->y + dy < 0 || player->y + dy >= BOARD_SIZE) {
    return;
  }

  // Check if the cell is empty
  if (board->cells[player->x + dx][player->y + dy] != CELL_EMPTY) {
    return;
  }

  // Move the player
  board->cells[player->x][player->y] = CELL_EMPTY;
  player->x += dx;
  player->y += dy;
  board->cells[player->x][player->y] = player->id;
}

// Define the function to check if a player has won
int check_win(game_board *board, player *player) {
  // Check if the player has occupied all the cells in a row, column, or diagonal
  for (int i = 0; i < BOARD_SIZE; i++) {
    // Check if the player has occupied all the cells in row i
    if (board->cells[i][player->x] == player->id && board->cells[i][(player->x + 1) % BOARD_SIZE] == player->id && board->cells[i][(player->x + 2) % BOARD_SIZE] == player->id && board->cells[i][(player->x + 3) % BOARD_SIZE] == player->id) {
      return 1;
    }

    // Check if the player has occupied all the cells in column i
    if (board->cells[player->y][i] == player->id && board->cells[(player->y + 1) % BOARD_SIZE][i] == player->id && board->cells[(player->y + 2) % BOARD_SIZE][i] == player->id && board->cells[(player->y + 3) % BOARD_SIZE][i] == player->id) {
      return 1;
    }
  }

  // Check if the player has occupied all the cells in the main diagonal
  if (board->cells[player->y][player->x] == player->id && board->cells[(player->y + 1) % BOARD_SIZE][(player->x + 1) % BOARD_SIZE] == player->id && board->cells[(player->y + 2) % BOARD_SIZE][(player->x + 2) % BOARD_SIZE] == player->id && board->cells[(player->y + 3) % BOARD_SIZE][(player->x + 3) % BOARD_SIZE] == player->id) {
    return 1;
  }

  // Check if the player has occupied all the cells in the secondary diagonal
  if (board->cells[player->y][BOARD_SIZE - 1 - player->x] == player->id && board->cells[(player->y + 1) % BOARD_SIZE][BOARD_SIZE - 2 - player->x] == player->id && board->cells[(player->y + 2) % BOARD_SIZE][BOARD_SIZE - 3 - player->x] == player->id && board->cells[(player->y + 3) % BOARD_SIZE][BOARD_SIZE - 4 - player->x] == player->id) {
    return 1;
  }

  // The player has not won yet
  return 0;
}

// Define the main function
int main() {
  // Initialize the game board
  game_board board;
  initialize_game_board(&board);

  // Create the players
  player players[MAX_PLAYERS];
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i].id = i + 1;
    players[i].score = 0;
    players[i].x = rand() % BOARD_SIZE;
    players[i].y = rand() % BOARD_SIZE;
  }

  // Print the initial game board
  print_game_board(&board);

  // Main game loop
  while (1) {
    // Get the current player's input
    int player_id;
    printf("Player %d's turn: ", player_id);
    scanf("%d", &player_id);

    // Get the player's move
    int dx, dy;
    printf("Enter your move (dx, dy): ");
    scanf("%d %d", &dx, &dy);

    // Move the player
    move_player(&board, &players[player_id - 1], dx, dy);

    // Print the updated game board
    print_game_board(&board);

    // Check if the player has won
    if (check_win(&board, &players[player_id - 1])) {
      // The player has won!
      printf("Player %d wins!\n", player_id);

      // Update the player's score
      players[player_id - 1].score++;

      // Check if the game is over
      int game_over = 1;
      for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].score < 3) {
          game_over = 0;
        }
      }

      if (game_over) {
        // The game is over!
        printf("Game over!\n");
        break;
      }
    }
  }

  return 0;
}