//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the map dimensions and obstacles
#define MAP_WIDTH 10
#define MAP_HEIGHT 10
int map[MAP_WIDTH][MAP_HEIGHT] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

// Define the start and goal positions
int start_x = 1;
int start_y = 1;
int goal_x = 8;
int goal_y = 8;

// Define the movement directions
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

// Function to check if a position is valid and not blocked
int is_valid(int x, int y) {
  return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT && map[x][y] == 0;
}

// Function to find the path using A* algorithm
int astar() {
  // Create a queue for storing the nodes to be visited
  int queue[MAP_WIDTH * MAP_HEIGHT][2];
  int front = 0;
  int rear = 0;

  // Add the start node to the queue
  queue[rear][0] = start_x;
  queue[rear][1] = start_y;
  rear++;

  // Create a visited array to keep track of visited nodes
  int visited[MAP_WIDTH][MAP_HEIGHT];
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      visited[i][j] = 0;
    }
  }

  // Create a distance array to store the distance from the start node
  int distance[MAP_WIDTH][MAP_HEIGHT];
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      distance[i][j] = -1;
    }
  }

  // Set the distance of the start node to 0
  distance[start_x][start_y] = 0;

  // Loop while the queue is not empty
  while (front < rear) {
    // Get the current node from the queue
    int current_x = queue[front][0];
    int current_y = queue[front][1];
    front++;

    // Check if the current node is the goal node
    if (current_x == goal_x && current_y == goal_y) {
      // Return the distance of the goal node
      return distance[current_x][current_y];
    }

    // Loop through the four possible movement directions
    for (int i = 0; i < 4; i++) {
      // Get the new position
      int new_x = current_x + dx[i];
      int new_y = current_y + dy[i];

      // Check if the new position is valid and not visited
      if (is_valid(new_x, new_y) && !visited[new_x][new_y]) {
        // Add the new position to the queue
        queue[rear][0] = new_x;
        queue[rear][1] = new_y;
        rear++;

        // Update the distance of the new position
        distance[new_x][new_y] = distance[current_x][current_y] + 1;

        // Mark the new position as visited
        visited[new_x][new_y] = 1;
      }
    }
  }

  // If the goal node was not found, return -1
  return -1;
}

// Main function
int main() {
  // Find the path using A* algorithm
  int distance = astar();

  // Print the distance
  printf("The shortest path from (%d, %d) to (%d, %d) is %d\n",
         start_x, start_y, goal_x, goal_y, distance);

  return 0;
}