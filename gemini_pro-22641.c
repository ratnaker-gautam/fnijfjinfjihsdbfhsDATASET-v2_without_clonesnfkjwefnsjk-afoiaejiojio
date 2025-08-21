//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int player_x, player_y;
int score = 0;
int level = 1;
int speed = 100000;

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }
}

void draw_player() {
  grid[player_y][player_x] = '<';
  grid[player_y][player_x + 1] = '=';
  grid[player_y][player_x + 2] = '>';
}

void draw_invaders() {
  for (int i = 0; i < level; i++) {
    for (int j = 0; j < WIDTH - 10; j++) {
      if (grid[i][j] == ' ') {
        grid[i][j] = '|';
        grid[i][j + 1] = 'O';
        grid[i][j + 2] = '|';
      }
    }
  }
}

void move_invaders() {
  for (int i = 0; i < level; i++) {
    for (int j = 0; j < WIDTH - 10; j++) {
      if (grid[i][j] == '|') {
        grid[i][j] = ' ';
        grid[i][j + 1] = ' ';
        grid[i][j + 2] = ' ';
        grid[i + 1][j] = '|';
        grid[i + 1][j + 1] = 'O';
        grid[i + 1][j + 2] = '|';
      }
    }
  }
}

void fire_invaders() {
  for (int i = 0; i < level; i++) {
    for (int j = 0; j < WIDTH - 10; j++) {
      if (grid[i][j] == 'O') {
        if (rand() % 100 == 0) {
          grid[i + 1][j] = '*';
        }
      }
    }
  }
}

void move_projectiles() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j] == '*') {
        grid[i][j] = ' ';
        grid[i + 1][j] = '*';
      }
    }
  }
}

void check_collisions() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j] == '*' && grid[i + 1][j] == '>') {
        grid[i][j] = ' ';
        grid[i + 1][j] = ' ';
        score += 100;
      } else if (grid[i][j] == '*' && grid[i + 1][j] == '=') {
        grid[i][j] = ' ';
        grid[i + 1][j] = ' ';
        player_y = -1;
      }
    }
  }
}

void draw_score() {
  printf("Score: %d\n", score);
}

void draw_level() {
  printf("Level: %d\n", level);
}

void game_over() {
  printf("\nGame Over!\n");
  printf("Score: %d\n", score);
}

void win() {
  printf("\nYou win!\n");
  printf("Score: %d\n", score);
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void update() {
  move_invaders();
  fire_invaders();
  move_projectiles();
  check_collisions();
}

void input() {
  char c = getchar();
  if (c == 'a' && player_x > 0) {
    player_x--;
  } else if (c == 'd' && player_x < WIDTH - 3) {
    player_x++;
  } else if (c == 'w' && player_y > 0) {
    player_y--;
  } else if (c == 's' && player_y < HEIGHT - 1) {
    player_y++;
  } else if (c == ' ') {
    grid[player_y][player_x + 1] = '*';
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  player_x = WIDTH / 2;
  player_y = HEIGHT - 1;
  while (player_y != -1) {
    draw_player();
    draw_invaders();
    draw_score();
    draw_level();
    print_grid();
    update();
    input();
    usleep(speed);
    system("clear");
    if (score >= 1000) {
      level++;
      speed -= 10000;
    }
    if (level > 5) {
      win();
      break;
    }
  }
  if (player_y == -1) {
    game_over();
  }
  return 0;
}