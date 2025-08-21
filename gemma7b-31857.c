//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 20

#define PLAYER_SIZE 2

typedef struct Player {
  int x;
  int y;
  char direction;
} Player;

Player player;

void initializePlayer() {
  player.x = MAX_WIDTH / 2;
  player.y = MAX_HEIGHT - 1;
  player.direction = 'N';
}

void drawMap() {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("P ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePlayer() {
  switch (player.direction) {
    case 'N':
      player.y--;
      break;
    case 'S':
      player.y++;
      break;
    case 'E':
      player.x++;
      break;
    case 'W':
      player.x--;
      break;
  }

  if (player.x < 0) {
    player.x = 0;
  }

  if (player.x >= MAX_WIDTH - PLAYER_SIZE) {
    player.x = MAX_WIDTH - PLAYER_SIZE - 1;
  }

  if (player.y < 0) {
    player.y = 0;
  }

  if (player.y >= MAX_HEIGHT - PLAYER_SIZE) {
    player.y = MAX_HEIGHT - PLAYER_SIZE - 1;
  }
}

int main() {
  initializePlayer();

  while (1) {
    drawMap();
    movePlayer();

    printf("Enter direction (N/S/E/W): ");
    char direction;
    scanf("%c", &direction);

    if (direction == 'Q') {
      break;
    }

    player.direction = direction;
  }

  return 0;
}