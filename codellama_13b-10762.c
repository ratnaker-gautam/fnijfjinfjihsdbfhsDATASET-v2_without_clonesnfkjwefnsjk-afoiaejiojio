//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: happy
int main() {
  int grid[10][10] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 1, 1, 1, 1, 0, 1, 0},
    {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
    {0, 1, 0, 1, 1, 1, 1, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  int startX = 1;
  int startY = 1;
  int endX = 8;
  int endY = 8;

  int path[10][10] = {0};
  int visited[10][10] = {0};

  // A* algorithm
  path[startX][startY] = 1;
  visited[startX][startY] = 1;
  int count = 0;
  while (path[endX][endY] == 0) {
    int minF = 10000;
    int minX = 0;
    int minY = 0;
    for (int x = 0; x < 10; x++) {
      for (int y = 0; y < 10; y++) {
        if (visited[x][y] == 0 && path[x][y] != 0 && path[x][y] < minF) {
          minF = path[x][y];
          minX = x;
          minY = y;
        }
      }
    }
    visited[minX][minY] = 1;
    path[minX][minY] = minF;
    count++;
    if (count > 100) {
      break;
    }
  }

  // Print path
  for (int x = 0; x < 10; x++) {
    for (int y = 0; y < 10; y++) {
      if (path[x][y] != 0) {
        printf("(%d, %d) ", x, y);
      }
    }
  }
  printf("\n");

  return 0;
}