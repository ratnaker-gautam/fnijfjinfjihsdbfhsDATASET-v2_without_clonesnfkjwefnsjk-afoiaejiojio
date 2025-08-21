//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: mind-bending
// A mystical journey through the labyrinth of C's mind

#include <stdio.h>
#include <stdlib.h>

// Define the arcane runes of our labyrinth
#define GRID_SIZE 10
#define WALL '#'
#define PLAYER '@'
#define DESTINATION '$'

// Craft our labyrinthine domain
char grid[GRID_SIZE][GRID_SIZE] = {
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', '#', '#', '#', ' ', ' ', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Declare our intrepid explorer
typedef struct {
  int x, y;
} Player;

// Embark on our pathfinding pilgrimage
void findThePath(Player *player, char **grid) {
  int visited[GRID_SIZE][GRID_SIZE] = {0};
  int queue[GRID_SIZE * GRID_SIZE][2];
  int front = 0, rear = 0;

  // Mark the player's starting point as visited
  visited[player->x][player->y] = 1;

  // Enqueue the player's initial position
  queue[rear][0] = player->x;
  queue[rear++][1] = player->y;

  // Search for the elusive destination
  while (front != rear) {
    int x = queue[front][0];
    int y = queue[front++][1];

    // Rejoice! We have found the destination
    if (grid[x][y] == DESTINATION) {
      printf("The destination has been reached!\n");
      return;
    }

    // Explore the uncharted territories
    if (x > 0 && grid[x - 1][y] != WALL && !visited[x - 1][y]) {
      queue[rear][0] = x - 1;
      queue[rear++][1] = y;
      visited[x - 1][y] = 1;
    }
    if (x < GRID_SIZE - 1 && grid[x + 1][y] != WALL && !visited[x + 1][y]) {
      queue[rear][0] = x + 1;
      queue[rear++][1] = y;
      visited[x + 1][y] = 1;
    }
    if (y > 0 && grid[x][y - 1] != WALL && !visited[x][y - 1]) {
      queue[rear][0] = x;
      queue[rear++][1] = y - 1;
      visited[x][y - 1] = 1;
    }
    if (y < GRID_SIZE - 1 && grid[x][y + 1] != WALL && !visited[x][y + 1]) {
      queue[rear][0] = x;
      queue[rear++][1] = y + 1;
      visited[x][y + 1] = 1;
    }
  }

  // Alas, the destination remains elusive
  printf("No path to the destination found.\n");
}

// Set the player's starting point
void initPlayer(Player *player) {
  player->x = 1;
  player->y = 1;
}

int main() {
  // Create our valiant player
  Player player;

  // Initialize their journey
  initPlayer(&player);

  // Embark on the pathfinding quest
  findThePath(&player, grid);

  return 0;
}