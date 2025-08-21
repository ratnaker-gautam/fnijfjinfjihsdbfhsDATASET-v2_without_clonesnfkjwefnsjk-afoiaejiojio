//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: mathematical
void main() {
  // Set up the game
  int rows = 10;
  int cols = 10;
  char grid[rows][cols];
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      grid[i][j] = ' ';
    }
  }
  // Draw the grid
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
  // Handle user input
  char input;
  while (1) {
    scanf("%c", &input);
    switch (input) {
      case 'w':
        // Move up
        for (int i = 0; i < rows; i++) {
          for (int j = 0; j < cols; j++) {
            if (grid[i][j] == ' ') {
              grid[i][j] = '*';
              break;
            }
          }
        }
        break;
      case 'a':
        // Move left
        for (int i = 0; i < rows; i++) {
          for (int j = 0; j < cols; j++) {
            if (grid[i][j] == ' ') {
              grid[i][j] = '*';
              break;
            }
          }
        }
        break;
      case 's':
        // Move down
        for (int i = 0; i < rows; i++) {
          for (int j = 0; j < cols; j++) {
            if (grid[i][j] == ' ') {
              grid[i][j] = '*';
              break;
            }
          }
        }
        break;
      case 'd':
        // Move right
        for (int i = 0; i < rows; i++) {
          for (int j = 0; j < cols; j++) {
            if (grid[i][j] == ' ') {
              grid[i][j] = '*';
              break;
            }
          }
        }
        break;
      case 'q':
        // Quit
        return;
    }
  }
}