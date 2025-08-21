//Gemma-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
  int i, j, x, y, map[MAX_SIZE][MAX_SIZE], distance[MAX_SIZE][MAX_SIZE], visited[MAX_SIZE][MAX_SIZE];
  time_t t;

  // Create a random map
  for (i = 0; i < MAX_SIZE; i++) {
    for (j = 0; j < MAX_SIZE; j++) {
      map[i][j] = rand() % 2;
    }
  }

  // Initialize distance and visited
  for (i = 0; i < MAX_SIZE; i++) {
    for (j = 0; j < MAX_SIZE; j++) {
      distance[i][j] = MAX_SIZE;
      visited[i][j] = 0;
    }
  }

  // Set the starting point
  x = 10;
  y = 10;

  // Calculate the distance to each cell
  distance[x][y] = 0;

  // Perform breadth-first search
  t = time(NULL);
  bfs(map, distance, visited, x, y);

  // Print the distance of each cell
  for (i = 0; i < MAX_SIZE; i++) {
    for (j = 0; j < MAX_SIZE; j++) {
      printf("%d ", distance[i][j]);
    }
    printf("\n");
  }

  // Print the time taken
  printf("Time taken: %ld seconds", time(NULL) - t);

  return 0;
}

void bfs(int **map, int **distance, int **visited, int x, int y) {
  int dx[] = {0, 1, 0, -1};
  int dy[] = {1, 0, -1, 0};
  visited[x][y] = 1;

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 && ny >= 0 && nx < MAX_SIZE && ny < MAX_SIZE && map[nx][ny] == 0 && distance[nx][ny] == MAX_SIZE && !visited[nx][ny]) {
      distance[nx][ny] = distance[x][y] + 1;
      bfs(map, distance, visited, nx, ny);
    }
  }
}