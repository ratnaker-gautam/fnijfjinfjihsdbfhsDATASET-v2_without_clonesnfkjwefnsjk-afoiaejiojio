//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 30

int map[ROWS][COLS];
int pacman_row, pacman_col;
int ghost_row, ghost_col;
int score;

void init_map() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      map[i][j] = 0;
    }
  }

  // Create the walls
  for (int i = 0; i < ROWS; i++) {
    map[i][0] = 1;
    map[i][COLS - 1] = 1;
  }
  for (int j = 0; j < COLS; j++) {
    map[0][j] = 1;
    map[ROWS - 1][j] = 1;
  }

  // Create the food
  for (int i = 1; i < ROWS - 1; i++) {
    for (int j = 1; j < COLS - 1; j++) {
      if (rand() % 10 == 0) {
        map[i][j] = 2;
      }
    }
  }

  // Create Pac-Man
  pacman_row = 10;
  pacman_col = 10;

  // Create the ghost
  ghost_row = 5;
  ghost_col = 15;

  // Set the score to 0
  score = 0;
}

void print_map() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (map[i][j] == 0) {
        printf("  ");
      } else if (map[i][j] == 1) {
        printf("##");
      } else if (map[i][j] == 2) {
        printf("••");
      } else if (map[i][j] == 3) {
        printf("©©");
      } else if (map[i][j] == 4) {
        printf("••");
      }
    }
    printf("\n");
  }
}

void move_pacman(int direction) {
  int new_row = pacman_row;
  int new_col = pacman_col;

  if (direction == 'w') {
    new_row--;
  } else if (direction == 's') {
    new_row++;
  } else if (direction == 'a') {
    new_col--;
  } else if (direction == 'd') {
    new_col++;
  }

  // Check if the new position is valid
  if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && map[new_row][new_col] != 1) {
    // Move Pac-Man to the new position
    map[pacman_row][pacman_col] = 0;
    pacman_row = new_row;
    pacman_col = new_col;

    // Check if Pac-Man ate any food
    if (map[pacman_row][pacman_col] == 2) {
      score++;
    }
  }
}

void move_ghost() {
  int new_row = ghost_row;
  int new_col = ghost_col;

  // Choose a random direction
  int direction = rand() % 4;

  if (direction == 0) {
    new_row--;
  } else if (direction == 1) {
    new_row++;
  } else if (direction == 2) {
    new_col--;
  } else if (direction == 3) {
    new_col++;
  }

  // Check if the new position is valid
  if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && map[new_row][new_col] != 1) {
    // Move the ghost to the new position
    map[ghost_row][ghost_col] = 0;
    ghost_row = new_row;
    ghost_col = new_col;

    // Check if the ghost ate Pac-Man
    if (ghost_row == pacman_row && ghost_col == pacman_col) {
      printf("Game over!\n");
      exit(0);
    }
  }
}

int main() {
  init_map();

  while (1) {
    // Print the map
    print_map();

    // Get the player's input
    char direction = getchar();

    // Move Pac-Man
    move_pacman(direction);

    // Move the ghost
    move_ghost();

    // Check if the player has eaten all of the food
    int food_count = 0;
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (map[i][j] == 2) {
          food_count++;
        }
      }
    }

    if (food_count == 0) {
      printf("You win!\n");
      exit(0);
    }
  }

  return 0;
}