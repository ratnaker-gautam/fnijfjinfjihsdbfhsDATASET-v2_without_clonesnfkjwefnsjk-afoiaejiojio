//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20

// Define the invaders' positions
int invaders_x[WIDTH] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int invaders_y[HEIGHT] = {0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2};

// Define the player's position
int player_x = WIDTH / 2;
int player_y = HEIGHT - 1;

// Define the direction of the invaders
int direction = 1;

// Game loop flag
int game_over = 0;

void draw_invaders() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (invaders_x[i] == player_x && invaders_y[j] == player_y) {
        printf("O ");
      } else if (invaders_x[i] >= 0 && invaders_x[i] < WIDTH && invaders_y[j] >= 0 && invaders_y[j] < HEIGHT) {
        printf("X ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_invaders() {
  for (int i = 0; i < WIDTH; i++) {
    invaders_x[i] += direction;
  }

  if (invaders_x[0] >= WIDTH - 1 || invaders_x[WIDTH - 1] <= 0) {
    direction *= -1;
  }
}

void move_player() {
  int key = getchar();

  switch (key) {
    case 'a':
      player_x--;
      break;
    case 'd':
      player_x++;
      break;
  }

  if (player_x < 0) {
    player_x = 0;
  } else if (player_x >= WIDTH - 1) {
    player_x = WIDTH - 1;
  }
}

void check_game_over() {
  if (invaders_y[0] >= HEIGHT - 1) {
    game_over = 1;
  }
}

int main() {
  while (!game_over) {
    draw_invaders();
    move_invaders();
    move_player();
    check_game_over();
  }

  draw_invaders();
  printf("Game Over!");

  return 0;
}