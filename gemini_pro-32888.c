//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10

// Define the player's character
#define PLAYER_CHAR '@'

// Define the enemy's character
#define ENEMY_CHAR 'E'

// Define the empty space character
#define EMPTY_CHAR ' '

// Define the wall character
#define WALL_CHAR '#'

// Define the number of enemies
#define NUM_ENEMIES 5

// Define the player's starting position
#define PLAYER_START_X 0
#define PLAYER_START_Y 0

// Define the enemy's starting position
#define ENEMY_START_X 9
#define ENEMY_START_Y 9

// Define the game's state
enum GameState {
  GAME_RUNNING,
  GAME_OVER,
  GAME_WON
};

// Define the game board
char board[BOARD_WIDTH][BOARD_HEIGHT];

// Define the player's position
int player_x = PLAYER_START_X;
int player_y = PLAYER_START_Y;

// Define the enemy's position
int enemy_x = ENEMY_START_X;
int enemy_y = ENEMY_START_Y;

// Define the game's state
enum GameState game_state = GAME_RUNNING;

// Function to initialize the game
void init_game() {
  // Set all of the board spaces to empty
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = EMPTY_CHAR;
    }
  }

  // Set the player's starting position
  board[player_x][player_y] = PLAYER_CHAR;

  // Set the enemy's starting position
  board[enemy_x][enemy_y] = ENEMY_CHAR;

  // Set the game's state to running
  game_state = GAME_RUNNING;
}

// Function to draw the game board
void draw_board() {
  // Clear the screen
  system("clear");

  // Print the game board
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(int dx, int dy) {
  // Check if the player is trying to move off the board
  if (player_x + dx < 0 || player_x + dx >= BOARD_WIDTH || player_y + dy < 0 || player_y + dy >= BOARD_HEIGHT) {
    return;
  }

  // Check if the player is trying to move into a wall
  if (board[player_x + dx][player_y + dy] == WALL_CHAR) {
    return;
  }

  // Move the player
  board[player_x][player_y] = EMPTY_CHAR;
  player_x += dx;
  player_y += dy;
  board[player_x][player_y] = PLAYER_CHAR;
}

// Function to move the enemy
void move_enemy() {
  // Get the difference between the enemy's position and the player's position
  int dx = player_x - enemy_x;
  int dy = player_y - enemy_y;

  // If the enemy is close to the player, move towards the player
  if (abs(dx) <= 1 && abs(dy) <= 1) {
    if (dx == 0) {
      if (dy > 0) {
        move_enemy(0, -1);
      } else {
        move_enemy(0, 1);
      }
    } else {
      if (dx > 0) {
        move_enemy(-1, 0);
      } else {
        move_enemy(1, 0);
      }
    }
  } else {
    // If the enemy is not close to the player, move randomly
    int direction = rand() % 4;
    switch (direction) {
      case 0:
        move_enemy(-1, 0);
        break;
      case 1:
        move_enemy(1, 0);
        break;
      case 2:
        move_enemy(0, -1);
        break;
      case 3:
        move_enemy(0, 1);
        break;
    }
  }
}


// Function to check if the player has won
int check_win() {
  // Check if the player has reached the exit
  if (player_x == BOARD_WIDTH - 1 && player_y == BOARD_HEIGHT - 1) {
    return 1;
  } else {
    return 0;
  }
}

// Function to check if the player has lost
int check_lose() {
  // Check if the player has been caught by the enemy
  if (player_x == enemy_x && player_y == enemy_y) {
    return 1;
  } else {
    return 0;
  }
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Draw the game board
  draw_board();

  // Main game loop
  while (game_state == GAME_RUNNING) {
    // Get the player's input
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'd':
        move_player(1, 0);
        break;
      case 'q':
        game_state = GAME_OVER;
        break;
    }

    // Move the enemy
    move_enemy();

    // Draw the game board
    draw_board();

    // Check if the player has won
    if (check_win()) {
      game_state = GAME_WON;
    }

    // Check if the player has lost
    if (check_lose()) {
      game_state = GAME_OVER;
    }
  }

  // Print the game over message
  if (game_state == GAME_OVER) {
    printf("Game over!\n");
  } else if (game_state == GAME_WON) {
    printf("You win!\n");
  }

  return 0;
}