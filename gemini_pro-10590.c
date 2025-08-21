//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

#define WALL '#'
#define EMPTY ' '
#define PACMAN '@'
#define GHOST 'G'
#define FRUIT '$'

int maze[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghosts[4][2];
int fruit_x, fruit_y;
int score;

void init_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        maze[i][j] = WALL;
      } else {
        maze[i][j] = EMPTY;
      }
    }
  }
}

void init_pacman() {
  pacman_x = WIDTH / 2;
  pacman_y = HEIGHT / 2;
}

void init_ghosts() {
  for (int i = 0; i < 4; i++) {
    ghosts[i][0] = rand() % WIDTH;
    ghosts[i][1] = rand() % HEIGHT;
  }
}

void init_fruit() {
  fruit_x = rand() % (WIDTH - 2) + 1;
  fruit_y = rand() % (HEIGHT - 2) + 1;
}

void draw_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

void move_pacman(int dx, int dy) {
  int new_x = pacman_x + dx;
  int new_y = pacman_y + dy;

  if (maze[new_y][new_x] != WALL) {
    maze[pacman_y][pacman_x] = EMPTY;
    pacman_x = new_x;
    pacman_y = new_y;
    maze[pacman_y][pacman_x] = PACMAN;
  }
}

void move_ghosts() {
  for (int i = 0; i < 4; i++) {
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;

    int new_x = ghosts[i][0] + dx;
    int new_y = ghosts[i][1] + dy;

    if (maze[new_y][new_x] != WALL) {
      maze[ghosts[i][1]][ghosts[i][0]] = EMPTY;
      ghosts[i][0] = new_x;
      ghosts[i][1] = new_y;
      maze[ghosts[i][1]][ghosts[i][0]] = GHOST;
    }
  }
}

void check_collisions() {
  for (int i = 0; i < 4; i++) {
    if (pacman_x == ghosts[i][0] && pacman_y == ghosts[i][1]) {
      printf("Game over! You lose.\n");
      exit(0);
    }
  }

  if (pacman_x == fruit_x && pacman_y == fruit_y) {
    score++;
    init_fruit();
  }
}

void update_score() {
  printf("Score: %d\n", score);
}

int main() {
  srand(time(NULL));

  init_maze();
  init_pacman();
  init_ghosts();
  init_fruit();

  draw_maze();

  while (1) {
    char input;
    scanf(" %c", &input);

    switch (input) {
      case 'w':
        move_pacman(0, -1);
        break;
      case 'a':
        move_pacman(-1, 0);
        break;
      case 's':
        move_pacman(0, 1);
        break;
      case 'd':
        move_pacman(1, 0);
        break;
    }

    move_ghosts();
    check_collisions();
    update_score();
    draw_maze();
  }

  return 0;
}