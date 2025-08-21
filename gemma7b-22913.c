//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

#define invader_WIDTH 5
#define invader_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define PLAYER_WIDTH 2
#define PLAYER_HEIGHT 2

#define PLAYER_SPEED 5

#define BULLET_SPEED 3

#define INVASION_SPEED 2

#define GAME_OVER_MSG "GAME OVER!"

// Global variables
int map[MAP_WIDTH][MAP_HEIGHT];
int invader[invader_WIDTH][invader_HEIGHT];
int bullet[BULLET_WIDTH][BULLET_HEIGHT];
int player[PLAYER_WIDTH][PLAYER_HEIGHT];
int player_x = 0;
int player_y = MAP_HEIGHT - 1;
int bullets_left = 10;
int invaders_alive = 1;

void draw_map() {
  for (int x = 0; x < MAP_WIDTH; x++) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
      printf("%c ", map[x][y]);
    }
    printf("\n");
  }
}

void draw_invaders() {
  for (int x = 0; x < invader_WIDTH; x++) {
    for (int y = 0; y < invader_HEIGHT; y++) {
      if (invader[x][y] == 1) {
        printf("%c ", invader[x][y]);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void draw_bullet() {
  for (int x = 0; x < BULLET_WIDTH; x++) {
    for (int y = 0; y < BULLET_HEIGHT; y++) {
      if (bullet[x][y] == 1) {
        printf("%c ", bullet[x][y]);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void draw_player() {
  for (int x = 0; x < PLAYER_WIDTH; x++) {
    for (int y = 0; y < PLAYER_HEIGHT; y++) {
      if (player[x][y] == 1) {
        printf("%c ", player[x][y]);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_player() {
  int direction = rand() % 4;

  switch (direction) {
    case 0:
      player_x--;
      break;
    case 1:
      player_x++;
      break;
    case 2:
      player_y--;
      break;
    case 3:
      player_y++;
      break;
  }

  if (player_x < 0) {
    player_x = 0;
  }
  if (player_x >= MAP_WIDTH - PLAYER_WIDTH) {
    player_x = MAP_WIDTH - PLAYER_WIDTH - 1;
  }
  if (player_y < 0) {
    player_y = 0;
  }
  if (player_y >= MAP_HEIGHT - PLAYER_HEIGHT) {
    player_y = MAP_HEIGHT - PLAYER_HEIGHT - 1;
  }
}

void shoot_bullet() {
  if (bullets_left > 0) {
    int bullet_x = player_x + 1;
    int bullet_y = player_y;

    bullet[bullet_x][bullet_y] = 1;

    bullets_left--;
  }
}

void move_invaders() {
  for (int x = 0; x < invader_WIDTH; x++) {
    for (int y = 0; y < invader_HEIGHT; y++) {
      invader[x][y] = 0;
    }
  }

  int direction = rand() % 2;

  switch (direction) {
    case 0:
      invaders_alive = 0;
      break;
    case 1:
      invaders_alive = 1;
      break;
  }

  if (invaders_alive) {
    invader[0][0] = 1;
  }

  for (int x = 0; x < invader_WIDTH; x++) {
    for (int y = 0; y < invader_HEIGHT; y++) {
      invader[x][y] = 1;
    }
  }
}

void game_loop() {
  draw_map();
  draw_invaders();
  draw_bullet();
  draw_player();

  move_player();
  shoot_bullet();
  move_invaders();

  if (invaders_alive == 0) {
    printf("%s\n", GAME_OVER_MSG);
  }
}

int main() {
  time_t t = time(NULL);
  srand(t);

  // Initialize the game map, invader, bullet, and player
  for (int x = 0; x < MAP_WIDTH; x++) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
      map[x][y] = 0;
    }
  }

  for (int x = 0; x < invader_WIDTH; x++) {
    for (int y = 0; y < invader_HEIGHT; y++) {
      invader[x][y] = 0;
    }
  }

  for (int x = 0; x < BULLET_WIDTH; x++) {
    for (int y = 0; y < BULLET_HEIGHT; y++) {
      bullet[x][y] = 0;
    }
  }

  for (int x = 0; x < PLAYER_WIDTH; x++) {
    for (int y = 0; y < PLAYER_HEIGHT; y++) {
      player[x][y] = 0;
    }
  }

  player_x = 0;
  player_y = MAP_HEIGHT - 1;
  bullets_left = 10;
  invaders_alive = 1;

  // Game loop
  while (invaders_alive) {
    game_loop();
  }

  return 0;
}