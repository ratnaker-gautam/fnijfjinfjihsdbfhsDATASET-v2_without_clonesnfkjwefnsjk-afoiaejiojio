//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Declare the global variables
int player_x, player_y;
char map[10][10];
bool game_over;

// Function to initialize the game
void init_game() {
  // Set the initial position of the player
  player_x = 0;
  player_y = 0;

  // Initialize the map with empty spaces
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      map[i][j] = ' ';
    }
  }

  // Set the walls of the haunted house
  for (int i = 0; i < 10; i++) {
    map[i][0] = '#';
    map[i][9] = '#';
  }
  for (int j = 0; j < 10; j++) {
    map[0][j] = '#';
    map[9][j] = '#';
  }

  // Place the player in the starting position
  map[player_x][player_y] = 'P';

  // Set the game over flag to false
  game_over = false;
}

// Function to print the game map
void print_map() {
  // Print the top border of the map
  printf("+---+---+---+---+---+---+---+---+---+---+\n");

  // Print each row of the map
  for (int i = 0; i < 10; i++) {
    printf("|");
    for (int j = 0; j < 10; j++) {
      printf(" %c |", map[i][j]);
    }
    printf("\n+---+---+---+---+---+---+---+---+---+---+\n");
  }
}

// Function to move the player
void move_player(char direction) {
  // Check if the player is trying to move out of the map
  if ((direction == 'w' && player_y == 0) ||
      (direction == 's' && player_y == 9) ||
      (direction == 'a' && player_x == 0) ||
      (direction == 'd' && player_x == 9)) {
    return;
  }

  // Check if the player is trying to move into a wall
  if (map[player_x][player_y] == '#') {
    return;
  }

  // Move the player in the specified direction
  switch (direction) {
    case 'w':
      player_y--;
      break;
    case 's':
      player_y++;
      break;
    case 'a':
      player_x--;
      break;
    case 'd':
      player_x++;
      break;
  }

  // Update the player's position on the map
  map[player_x][player_y] = 'P';
}

// Function to check if the player has won the game
bool check_win() {
  // Check if the player has reached the exit
  if (player_x == 9 && player_y == 9) {
    return true;
  }

  // Otherwise, the player has not won yet
  return false;
}

// Function to check if the player has lost the game
bool check_lose() {
  // Check if the player has been caught by a ghost
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (map[i][j] == 'G' && i == player_x && j == player_y) {
        return true;
      }
    }
  }

  // Otherwise, the player has not lost yet
  return false;
}

// Function to update the game state
void update_game() {
  // Check if the player has won the game
  if (check_win()) {
    printf("You win!\n");
    game_over = true;
    return;
  }

  // Check if the player has lost the game
  if (check_lose()) {
    printf("You lose!\n");
    game_over = true;
    return;
  }

  // Move the ghosts
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (map[i][j] == 'G') {
        // Choose a random direction for the ghost to move
        int direction = rand() % 4;

        // Move the ghost in the chosen direction
        switch (direction) {
          case 0:
            move_player('w');
            break;
          case 1:
            move_player('s');
            break;
          case 2:
            move_player('a');
            break;
          case 3:
            move_player('d');
            break;
        }
      }
    }
  }
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Print the initial game map
  print_map();

  // Game loop
  while (!game_over) {
    // Get the player's input
    char direction;
    printf("Enter a direction (w, s, a, d): ");
    scanf(" %c", &direction);

    // Move the player
    move_player(direction);

    // Update the game state
    update_game();

    // Print the updated game map
    print_map();
  }

  return 0;
}