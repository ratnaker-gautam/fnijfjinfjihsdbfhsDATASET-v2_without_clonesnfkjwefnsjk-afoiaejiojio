//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map size
#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// Define the number of obstacles
#define NUM_OBSTACLES 100

// Define the obstacle size
#define OBSTACLE_SIZE 5

// Define the start and goal positions
int start_x = 0;
int start_y = 0;
int goal_x = 99;
int goal_y = 99;

// Create the map
int map[MAP_WIDTH][MAP_HEIGHT];

// Create the obstacle list
int obstacles[NUM_OBSTACLES][2];

// Initialize the map
void init_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      map[i][j] = 0;
    }
  }
}

// Generate obstacles
void generate_obstacles() {
  for (int i = 0; i < NUM_OBSTACLES; i++) {
    int x = rand() % MAP_WIDTH;
    int y = rand() % MAP_HEIGHT;
    obstacles[i][0] = x;
    obstacles[i][1] = y;
    for (int j = x; j < x + OBSTACLE_SIZE; j++) {
      for (int k = y; k < y + OBSTACLE_SIZE; k++) {
        map[j][k] = 1;
      }
    }
  }
}

// Print the map
void print_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      if (map[i][j] == 1) {
        printf("█");
      } else if (i == start_x && j == start_y) {
        printf("S");
      } else if (i == goal_x && j == goal_y) {
        printf("G");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Find the path using the A* algorithm
int find_path() {
  // Create the open and closed lists
  int open_list[MAP_WIDTH * MAP_HEIGHT];
  int closed_list[MAP_WIDTH * MAP_HEIGHT];

  // Initialize the open list
  open_list[0] = start_x * MAP_WIDTH + start_y;

  // While the open list is not empty
  while (open_list[0] != -1) {
    // Get the current node
    int current_x = open_list[0] / MAP_WIDTH;
    int current_y = open_list[0] % MAP_WIDTH;

    // Remove the current node from the open list
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
      if (open_list[i] == current_x * MAP_WIDTH + current_y) {
        open_list[i] = open_list[MAP_WIDTH * MAP_HEIGHT - 1];
        open_list[MAP_WIDTH * MAP_HEIGHT - 1] = -1;
        break;
      }
    }

    // Add the current node to the closed list
    closed_list[current_x * MAP_WIDTH + current_y] = 1;

    // Check if the current node is the goal
    if (current_x == goal_x && current_y == goal_y) {
      return 1;
    }

    // Get the neighbors of the current node
    int neighbors[4][2] = {
        {current_x - 1, current_y},
        {current_x + 1, current_y},
        {current_x, current_y - 1},
        {current_x, current_y + 1},
    };

    // For each neighbor
    for (int i = 0; i < 4; i++) {
      // Check if the neighbor is valid
      int neighbor_x = neighbors[i][0];
      int neighbor_y = neighbors[i][1];
      if (neighbor_x >= 0 && neighbor_x < MAP_WIDTH && neighbor_y >= 0 && neighbor_y < MAP_HEIGHT && map[neighbor_x][neighbor_y] == 0 && closed_list[neighbor_x * MAP_WIDTH + neighbor_y] == 0) {
        // Add the neighbor to the open list
        open_list[MAP_WIDTH * MAP_HEIGHT - 1] = neighbor_x * MAP_WIDTH + neighbor_y;
      }
    }
  }

  // No path found
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the map
  init_map();

  // Generate obstacles
  generate_obstacles();

  // Print the map
  print_map();

  // Find the path
  int path_found = find_path();

  // Print the result
  if (path_found) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}