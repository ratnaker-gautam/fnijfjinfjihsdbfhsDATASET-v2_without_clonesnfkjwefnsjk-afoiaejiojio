//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define ROWS 20
#define COLS 40
#define PACMAN 'O'
#define WALL '#'
#define FOOD '.'
#define GHOST 'G'

struct position {
  int x;
  int y;
};

struct game {
  char grid[ROWS][COLS];
  struct position pacman;
  struct position ghosts[4];
  int score;
  int lives;
};

void init_game(struct game *game) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
        game->grid[i][j] = WALL;
      } else {
        game->grid[i][j] = FOOD;
      }
    }
  }

  game->pacman.x = 10;
  game->pacman.y = 10;
  game->grid[game->pacman.x][game->pacman.y] = PACMAN;

  for (int i = 0; i < 4; i++) {
    game->ghosts[i].x = rand() % (ROWS - 2) + 1;
    game->ghosts[i].y = rand() % (COLS - 2) + 1;
    game->grid[game->ghosts[i].x][game->ghosts[i].y] = GHOST;
  }

  game->score = 0;
  game->lives = 3;
}

void print_game(struct game *game) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", game->grid[i][j]);
    }
    printf("\n");
  }
}

void move_pacman(struct game *game, int dir) {
  switch (dir) {
    case 'W':
    case 'w':
      if (game->grid[game->pacman.x - 1][game->pacman.y] != WALL) {
        game->grid[game->pacman.x][game->pacman.y] = FOOD;
        game->pacman.x--;
        game->grid[game->pacman.x][game->pacman.y] = PACMAN;
      }
      break;
    case 'S':
    case 's':
      if (game->grid[game->pacman.x + 1][game->pacman.y] != WALL) {
        game->grid[game->pacman.x][game->pacman.y] = FOOD;
        game->pacman.x++;
        game->grid[game->pacman.x][game->pacman.y] = PACMAN;
      }
      break;
    case 'A':
    case 'a':
      if (game->grid[game->pacman.x][game->pacman.y - 1] != WALL) {
        game->grid[game->pacman.x][game->pacman.y] = FOOD;
        game->pacman.y--;
        game->grid[game->pacman.x][game->pacman.y] = PACMAN;
      }
      break;
    case 'D':
    case 'd':
      if (game->grid[game->pacman.x][game->pacman.y + 1] != WALL) {
        game->grid[game->pacman.x][game->pacman.y] = FOOD;
        game->pacman.y++;
        game->grid[game->pacman.x][game->pacman.y] = PACMAN;
      }
      break;
  }
}

void move_ghosts(struct game *game) {
  for (int i = 0; i < 4; i++) {
    int dx = game->pacman.x - game->ghosts[i].x;
    int dy = game->pacman.y - game->ghosts[i].y;
    if (abs(dx) > abs(dy)) {
      if (dx > 0) {
        if (game->grid[game->ghosts[i].x + 1][game->ghosts[i].y] != WALL) {
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = FOOD;
          game->ghosts[i].x++;
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = GHOST;
        }
      } else {
        if (game->grid[game->ghosts[i].x - 1][game->ghosts[i].y] != WALL) {
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = FOOD;
          game->ghosts[i].x--;
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = GHOST;
        }
      }
    } else {
      if (dy > 0) {
        if (game->grid[game->ghosts[i].x][game->ghosts[i].y + 1] != WALL) {
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = FOOD;
          game->ghosts[i].y++;
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = GHOST;
        }
      } else {
        if (game->grid[game->ghosts[i].x][game->ghosts[i].y - 1] != WALL) {
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = FOOD;
          game->ghosts[i].y--;
          game->grid[game->ghosts[i].x][game->ghosts[i].y] = GHOST;
        }
      }
    }
  }
}

int check_collisions(struct game *game) {
  for (int i = 0; i < 4; i++) {
    if (game->pacman.x == game->ghosts[i].x && game->pacman.y == game->ghosts[i].y) {
      return 1;
    }
  }
  return 0;
}

int main() {
  struct game game;
  init_game(&game);

  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  while (game.lives > 0) {
    print_game(&game);

    char dir;
    read(STDIN_FILENO, &dir, 1);

    move_pacman(&game, dir);
    move_ghosts(&game);

    if (check_collisions(&game)) {
      game.lives--;
      init_game(&game);
    }

    if (game.score == ROWS * COLS - 4) {
      printf("You win!\n");
      break;
    }
  }

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return 0;
}