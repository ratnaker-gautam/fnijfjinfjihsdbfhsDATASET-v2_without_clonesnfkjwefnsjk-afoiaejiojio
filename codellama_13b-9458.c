//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: complex
void main() {
  int grid[10][10];
  int gridSize = 10;
  int numGenerations = 100;
  int numAlive = 0;

  for (int i = 0; i < gridSize; i++) {
    for (int j = 0; j < gridSize; j++) {
      grid[i][j] = 0;
    }
  }

  grid[gridSize / 2][gridSize / 2] = 1;

  for (int i = 0; i < numGenerations; i++) {
    numAlive = 0;

    for (int i = 0; i < gridSize; i++) {
      for (int j = 0; j < gridSize; j++) {
        int numNeighbors = 0;

        for (int k = -1; k <= 1; k++) {
          for (int l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) {
              continue;
            }

            int x = (i + k + gridSize) % gridSize;
            int y = (j + l + gridSize) % gridSize;

            numNeighbors += grid[x][y];
          }
        }

        if (grid[i][j] == 1) {
          if (numNeighbors < 2 || numNeighbors > 3) {
            grid[i][j] = 0;
          }
        } else {
          if (numNeighbors == 3) {
            grid[i][j] = 1;
            numAlive++;
          }
        }
      }
    }

    printf("Generation %d: %d cells alive\n", i + 1, numAlive);
  }
}