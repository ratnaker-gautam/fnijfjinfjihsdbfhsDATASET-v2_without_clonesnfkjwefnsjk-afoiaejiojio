//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 20

enum cell_status { DEAD, ALIVE };

struct cell {
  enum cell_status status;
  int neighbors;
};

struct game {
  struct cell grid[HEIGHT][WIDTH];
};

void init_game(struct game *game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      game->grid[i][j].status = DEAD;
      game->grid[i][j].neighbors = 0;
    }
  }
}

void display_game(struct game *game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (game->grid[i][j].status == DEAD) {
        printf(".");
      } else {
        printf("*");
      }
    }
    printf("\n");
  }
}

void update_game(struct game *game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = 0;

      // Check the neighbors of the current cell
      for (int ii = -1; ii <= 1; ii++) {
        for (int jj = -1; jj <= 1; jj++) {
          if (i + ii < 0 || i + ii >= HEIGHT || j + jj < 0 || j + jj >= WIDTH) {
            continue;
          }

          if (game->grid[i + ii][j + jj].status == ALIVE) {
            neighbors++;
          }
        }
      }

      // Update the status of the current cell
      if (game->grid[i][j].status == DEAD) {
        if (neighbors == 3) {
          game->grid[i][j].status = ALIVE;
        }
      } else {
        if (neighbors < 2 || neighbors > 3) {
          game->grid[i][j].status = DEAD;
        }
      }
    }
  }
}

int main() {
  struct game game;

  init_game(&game);

  // Add some random cells to the game
  for (int i = 0; i < HEIGHT * WIDTH / 10; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    game.grid[y][x].status = ALIVE;
  }

  // Display the initial state of the game
  display_game(&game);

  // Update the game and display the new state
  for (int i = 0; i < 100; i++) {
    printf("Generation %d\n", i + 1);
    printf("Press any key to continue...\n");
    getchar();

    update_game(&game);
    display_game(&game);
  }

  return 0;
}