//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
/*
 * Procedural Generation Rogue-like Game
 *
 * Generates a random maze and allows the player to navigate it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Maze cell types
#define WALL 0
#define FLOOR 1
#define PLAYER 2

// Maze generation functions
void generate_maze(int maze[MAZE_WIDTH][MAZE_HEIGHT]) {
  // Initialize maze with walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      maze[i][j] = WALL;
    }
  }

  // Set starting position
  int start_x = rand() % MAZE_WIDTH;
  int start_y = rand() % MAZE_HEIGHT;
  maze[start_x][start_y] = PLAYER;

  // Generate maze
  while (1) {
    // Find a random empty cell
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;
    if (maze[x][y] != WALL) continue;

    // Mark cell as wall
    maze[x][y] = WALL;

    // Check for adjacent walls
    int adj_walls = 0;
    if (x > 0 && maze[x - 1][y] == WALL) adj_walls++;
    if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == WALL) adj_walls++;
    if (y > 0 && maze[x][y - 1] == WALL) adj_walls++;
    if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == WALL) adj_walls++;

    // Add floor to cell
    if (adj_walls >= 3) {
      maze[x][y] = FLOOR;
    }

    // Check if maze is complete
    int total_walls = 0;
    for (int i = 0; i < MAZE_WIDTH; i++) {
      for (int j = 0; j < MAZE_HEIGHT; j++) {
        if (maze[i][j] == WALL) total_walls++;
      }
    }
    if (total_walls == 0) break;
  }
}

// Maze rendering functions
void render_maze(int maze[MAZE_WIDTH][MAZE_HEIGHT]) {
  // Print maze
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j] == WALL) {
        printf("#");
      } else if (maze[i][j] == PLAYER) {
        printf("@");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Game logic functions
void move_player(int maze[MAZE_WIDTH][MAZE_HEIGHT], int direction) {
  int player_x = 0;
  int player_y = 0;

  // Find player position
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      if (maze[i][j] == PLAYER) {
        player_x = i;
        player_y = j;
        break;
      }
    }
  }

  // Move player
  switch (direction) {
    case 'w':
      player_y--;
      break;
    case 'a':
      player_x--;
      break;
    case 's':
      player_y++;
      break;
    case 'd':
      player_x++;
      break;
  }

  // Check for wall collision
  if (maze[player_x][player_y] == WALL) {
    return;
  }

  // Move player
  maze[player_x][player_y] = PLAYER;
  maze[player_x + 1][player_y] = WALL;
  maze[player_x - 1][player_y] = WALL;
  maze[player_x][player_y + 1] = WALL;
  maze[player_x][player_y - 1] = WALL;
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Initialize maze
  int maze[MAZE_WIDTH][MAZE_HEIGHT];
  generate_maze(maze);

  // Render maze
  render_maze(maze);

  // Game loop
  while (1) {
    // Get player input
    char input = getchar();

    // Move player
    move_player(maze, input);

    // Render maze
    render_maze(maze);
  }

  return 0;
}