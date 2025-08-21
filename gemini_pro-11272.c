//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define ENEMIES 20
#define PLAYER_X WIDTH / 2
#define PLAYER_Y HEIGHT - 1

typedef struct {
  int x;
  int y;
  int dx;
  int dy;
} Enemy;

typedef struct {
  int x;
  int y;
} Player;

void draw_screen(char screen[HEIGHT][WIDTH], Enemy enemies[], Player player) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      char c = ' ';
      for (int k = 0; k < ENEMIES; k++) {
        if (enemies[k].x == j && enemies[k].y == i) {
          c = 'X';
        }
      }
      if (player.x == j && player.y == i) {
        c = '^';
      }
      screen[i][j] = c;
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", screen[i][j]);
    }
    printf("\n");
  }
}

void move_enemies(Enemy enemies[]) {
  for (int i = 0; i < ENEMIES; i++) {
    enemies[i].x += enemies[i].dx;
    enemies[i].y += enemies[i].dy;
    if (enemies[i].x < 0 || enemies[i].x > WIDTH) {
      enemies[i].dx *= -1;
    }
    if (enemies[i].y < 0 || enemies[i].y > HEIGHT) {
      enemies[i].dy *= -1;
    }
  }
}

void move_player(Player *player, char input) {
  if (input == 'a' && player->x > 0) {
    player->x--;
  } else if (input == 'd' && player->x < WIDTH - 1) {
    player->x++;
  }
}

int main() {
  srand(time(NULL));
  char screen[HEIGHT][WIDTH];
  Enemy enemies[ENEMIES];
  Player player = {PLAYER_X, PLAYER_Y};

  for (int i = 0; i < ENEMIES; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].dx = rand() % 2 ? 1 : -1;
    enemies[i].dy = rand() % 2 ? 1 : -1;
  }

  while (1) {
    char input;
    scanf("%c", &input);
    move_enemies(enemies);
    move_player(&player, input);
    draw_screen(screen, enemies, player);
    usleep(100000);
  }

  return 0;
}