//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the knight's moves
int knight_moves[8][2] = {
  {1, 2},
  {2, 1},
  {2, -1},
  {1, -2},
  {-1, -2},
  {-2, -1},
  {-2, 1},
  {-1, 2}
};

// Define the board size
#define BOARD_SIZE 8

// Define the robot's position
int robot_x = 0;
int robot_y = 0;

// Define the goal position
int goal_x = 7;
int goal_y = 7;

// Define the number of moves
int num_moves = 0;

// Print the board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i == robot_x && j == robot_y) {
        printf("R");
      } else if (i == goal_x && j == goal_y) {
        printf("G");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

// Check if the robot is at the goal
int is_at_goal() {
  return robot_x == goal_x && robot_y == goal_y;
}

// Move the robot
void move_robot(int dx, int dy) {
  robot_x += dx;
  robot_y += dy;
  num_moves++;
}

// Get a random move
int get_random_move() {
  return rand() % 8;
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Print the initial board
  print_board();

  // While the robot is not at the goal
  while (!is_at_goal()) {
    // Get a random move
    int move = get_random_move();

    // Move the robot
    move_robot(knight_moves[move][0], knight_moves[move][1]);

    // Print the board
    print_board();
  }

  // Print the number of moves
  printf("Number of moves: %d\n", num_moves);

  return 0;
}