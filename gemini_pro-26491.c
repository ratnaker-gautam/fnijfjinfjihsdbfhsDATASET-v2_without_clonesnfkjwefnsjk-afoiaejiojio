//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the game board dimensions
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10

// Define the player's starting position
#define PLAYER_START_X 0
#define PLAYER_START_Y 0

// Define the goal's position
#define GOAL_X 9
#define GOAL_Y 9

// Define the types of tiles
#define TILE_EMPTY 0
#define TILE_WALL 1
#define TILE_PLAYER 2
#define TILE_GOAL 3

// Define the directions
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Define the game state
#define STATE_PLAYING 0
#define STATE_WON 1
#define STATE_LOST 2

// Define the colors
#define COLOR_BLACK "\x1b[30m"
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_RESET "\x1b[0m"

// Define the game board
int board[BOARD_WIDTH][BOARD_HEIGHT] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the player's position
int player_x = PLAYER_START_X;
int player_y = PLAYER_START_Y;

// Define the game state
int state = STATE_PLAYING;

// Define the function to draw the game board
void draw_board() {
  // Clear the screen
  printf("\x1b[2J");

  // Draw the top border
  printf(COLOR_WHITE "+");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("---+");
  }
  printf("\n");

  // Draw the game board
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    printf(COLOR_WHITE "|");
    for (int x = 0; x < BOARD_WIDTH; x++) {
      switch (board[x][y]) {
        case TILE_EMPTY:
          printf("   ");
          break;
        case TILE_WALL:
          printf(" # ");
          break;
        case TILE_PLAYER:
          printf(" @ ");
          break;
        case TILE_GOAL:
          printf(" G ");
          break;
      }
    }
    printf(COLOR_WHITE "|\n");
  }

  // Draw the bottom border
  printf(COLOR_WHITE "+");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("---+");
  }
  printf("\n");
}

// Define the function to move the player
void move_player(int direction) {
  // Get the player's new position
  int new_x = player_x;
  int new_y = player_y;

  switch (direction) {
    case DIR_UP:
      new_y--;
      break;
    case DIR_RIGHT:
      new_x++;
      break;
    case DIR_DOWN:
      new_y++;
      break;
    case DIR_LEFT:
      new_x--;
      break;
  }

  // Check if the player's new position is valid
  if (new_x < 0 || new_x >= BOARD_WIDTH || new_y < 0 || new_y >= BOARD_HEIGHT || board[new_x][new_y] == TILE_WALL) {
    return;
  }

  // Move the player to the new position
  board[player_x][player_y] = TILE_EMPTY;
  board[new_x][new_y] = TILE_PLAYER;
  player_x = new_x;
  player_y = new_y;
}

// Define the function to check if the player has won
int check_win() {
  // Check if the player is on the goal
  if (player_x == GOAL_X && player_y == GOAL_Y) {
    return 1;
  }

  // The player has not won yet
  return 0;
}

// Define the function to check if the player has lost
int check_lose() {
  // Check if the player has no valid moves
  int can_move_up = (player_y > 0 && board[player_x][player_y - 1] != TILE_WALL);
  int can_move_right = (player_x < BOARD_WIDTH - 1 && board[player_x + 1][player_y] != TILE_WALL);
  int can_move_down = (player_y < BOARD_HEIGHT - 1 && board[player_x][player_y + 1] != TILE_WALL);
  int can_move_left = (player_x > 0 && board[player_x - 1][player_y] != TILE_WALL);

  if (!can_move_up && !can_move_right && !can_move_down && !can_move_left) {
    return 1;
  }

  // The player has not lost yet
  return 0;
}

// Define the function to play the game
void play_game() {
  // Draw the game board
  draw_board();

  // While the game is still playing
  while (state == STATE_PLAYING) {
    // Get the player's input
    int direction = -1;
    while (direction == -1) {
      printf("Enter a direction (up, right, down, left): ");
      char input[10];
      scanf("%s", input);

      if (strcmp(input, "up") == 0) {
        direction = DIR_UP;
      } else if (strcmp(input, "right") == 0) {
        direction = DIR_RIGHT;
      } else if (strcmp(input, "down") == 0) {
        direction = DIR_DOWN;
      } else if (strcmp(input, "left") == 0) {
        direction = DIR_LEFT;
      }
    }

    // Move the player
    move_player(direction);

    // Check if the player has won
    if (check_win()) {
      state = STATE_WON;
    }

    // Check if the player has lost
    if (check_lose()) {
      state = STATE_LOST;
    }

    // Draw the game board
    draw_board();
  }

  // Print the game over message
  if (state == STATE_WON) {
    printf(COLOR_GREEN "You won!\n" COLOR_RESET);
  } else if (state == STATE_LOST) {
    printf(COLOR_RED "You lost!\n" COLOR_RESET);
  }
}

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}