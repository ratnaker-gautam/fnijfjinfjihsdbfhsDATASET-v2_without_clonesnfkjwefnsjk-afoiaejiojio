//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the room types
#define ROOM_EMPTY 0
#define ROOM_PLAYER 1
#define ROOM_GHOST 2
#define ROOM_WALL 3

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_GAME_OVER 1

// Define the player movement directions
#define MOVE_UP 0
#define MOVE_DOWN 1
#define MOVE_LEFT 2
#define MOVE_RIGHT 3

// Define the game board size
#define BOARD_SIZE 10

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create the player position
int player_x = 5;
int player_y = 5;

// Create the ghost position
int ghost_x = 0;
int ghost_y = 0;

// Create the game state
int game_state = GAME_STATE_PLAYING;

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ROOM_EMPTY;
    }
  }

  // Place the player in the center of the board
  board[player_x][player_y] = ROOM_PLAYER;

  // Place the ghost in a random location on the board
  srand(time(NULL));
  ghost_x = rand() % BOARD_SIZE;
  ghost_y = rand() % BOARD_SIZE;
  board[ghost_x][ghost_y] = ROOM_GHOST;

  // Place walls around the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[0][i] = ROOM_WALL;
    board[BOARD_SIZE - 1][i] = ROOM_WALL;
    board[i][0] = ROOM_WALL;
    board[i][BOARD_SIZE - 1] = ROOM_WALL;
  }
}

// Draw the game board
void draw_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case ROOM_EMPTY:
          printf(" ");
          break;
        case ROOM_PLAYER:
          printf("P");
          break;
        case ROOM_GHOST:
          printf("G");
          break;
        case ROOM_WALL:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Move the player
void move_player(int direction) {
  switch (direction) {
    case MOVE_UP:
      if (board[player_x - 1][player_y] != ROOM_WALL) {
        board[player_x][player_y] = ROOM_EMPTY;
        player_x--;
        board[player_x][player_y] = ROOM_PLAYER;
      }
      break;
    case MOVE_DOWN:
      if (board[player_x + 1][player_y] != ROOM_WALL) {
        board[player_x][player_y] = ROOM_EMPTY;
        player_x++;
        board[player_x][player_y] = ROOM_PLAYER;
      }
      break;
    case MOVE_LEFT:
      if (board[player_x][player_y - 1] != ROOM_WALL) {
        board[player_x][player_y] = ROOM_EMPTY;
        player_y--;
        board[player_x][player_y] = ROOM_PLAYER;
      }
      break;
    case MOVE_RIGHT:
      if (board[player_x][player_y + 1] != ROOM_WALL) {
        board[player_x][player_y] = ROOM_EMPTY;
        player_y++;
        board[player_x][player_y] = ROOM_PLAYER;
      }
      break;
  }
}

// Move the ghost
void move_ghost() {
  int dx = player_x - ghost_x;
  int dy = player_y - ghost_y;

  if (abs(dx) > abs(dy)) {
    if (dx > 0) {
      if (board[ghost_x + 1][ghost_y] != ROOM_WALL) {
        board[ghost_x][ghost_y] = ROOM_EMPTY;
        ghost_x++;
        board[ghost_x][ghost_y] = ROOM_GHOST;
      }
    } else {
      if (board[ghost_x - 1][ghost_y] != ROOM_WALL) {
        board[ghost_x][ghost_y] = ROOM_EMPTY;
        ghost_x--;
        board[ghost_x][ghost_y] = ROOM_GHOST;
      }
    }
  } else {
    if (dy > 0) {
      if (board[ghost_x][ghost_y + 1] != ROOM_WALL) {
        board[ghost_x][ghost_y] = ROOM_EMPTY;
        ghost_y++;
        board[ghost_x][ghost_y] = ROOM_GHOST;
      }
    } else {
      if (board[ghost_x][ghost_y - 1] != ROOM_WALL) {
        board[ghost_x][ghost_y] = ROOM_EMPTY;
        ghost_y--;
        board[ghost_x][ghost_y] = ROOM_GHOST;
      }
    }
  }
}

// Check if the game is over
void check_game_over() {
  if (player_x == ghost_x && player_y == ghost_y) {
    game_state = GAME_STATE_GAME_OVER;
  }
}

// Main game loop
int main() {
  init_board();

  while (game_state == GAME_STATE_PLAYING) {
    draw_board();

    int direction;
    printf("Enter a direction (0: up, 1: down, 2: left, 3: right): ");
    scanf("%d", &direction);

    move_player(direction);
    move_ghost();
    check_game_over();
  }

  if (game_state == GAME_STATE_GAME_OVER) {
    printf("Game over!\n");
  }

  return 0;
}