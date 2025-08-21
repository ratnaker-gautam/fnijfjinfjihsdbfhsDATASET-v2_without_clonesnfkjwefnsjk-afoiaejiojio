//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: surprised
int main() {
  int x, y, dx, dy, maze[100][100];
  char input;
  // Initialize the maze
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      maze[i][j] = 0;
    }
  }
  // Set the starting point
  x = 0;
  y = 0;
  maze[x][y] = 1;
  // Set the ending point
  dx = 99;
  dy = 99;
  maze[dx][dy] = 2;
  // Set the direction of movement
  input = 's';
  while (x != dx || y != dy) {
    switch (input) {
      case 's':
        if (maze[x + 1][y] == 0) {
          maze[x + 1][y] = 1;
          x++;
        } else {
          input = 'w';
        }
        break;
      case 'w':
        if (maze[x - 1][y] == 0) {
          maze[x - 1][y] = 1;
          x--;
        } else {
          input = 'a';
        }
        break;
      case 'a':
        if (maze[x][y - 1] == 0) {
          maze[x][y - 1] = 1;
          y--;
        } else {
          input = 'd';
        }
        break;
      case 'd':
        if (maze[x][y + 1] == 0) {
          maze[x][y + 1] = 1;
          y++;
        } else {
          input = 's';
        }
        break;
    }
  }
  // Print the maze
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      if (maze[i][j] == 0) {
        printf(" ");
      } else if (maze[i][j] == 1) {
        printf("O");
      } else if (maze[i][j] == 2) {
        printf("X");
      }
    }
    printf("\n");
  }
  return 0;
}