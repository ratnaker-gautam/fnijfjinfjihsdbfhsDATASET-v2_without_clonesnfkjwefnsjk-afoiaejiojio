//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 80
#define MAX_Y 25
#define MAX_INVADERS 100
#define MAX_BULLETS 100
#define MAX_LASERS 100

typedef struct invader {
  int x, y;
  int dx, dy;
  int type;
  int health;
} invader;

typedef struct bullet {
  int x, y;
  int dx, dy;
  int type;
} bullet;

typedef struct laser {
  int x, y;
  int dx, dy;
  int type;
} laser;

invader invaders[MAX_INVADERS];
int num_invaders;

bullet bullets[MAX_BULLETS];
int num_bullets;

laser lasers[MAX_LASERS];
int num_lasers;

int player_x, player_y;
int player_health;
int player_score;

int level;
int game_over;

void initialize_game() {
  // Initialize invaders
  num_invaders = 0;
  for (int i = 0; i < MAX_INVADERS; i++) {
    invaders[i].x = rand() % MAX_X;
    invaders[i].y = rand() % MAX_Y;
    invaders[i].dx = 1;
    invaders[i].dy = 1;
    invaders[i].type = rand() % 3;
    invaders[i].health = 1;
  }

  // Initialize bullets
  num_bullets = 0;

  // Initialize lasers
  num_lasers = 0;

  // Initialize player
  player_x = MAX_X / 2;
  player_y = MAX_Y - 1;
  player_health = 3;
  player_score = 0;

  // Initialize level
  level = 1;

  // Initialize game over
  game_over = 0;
}

void draw_game() {
  // Clear the screen
  printf("\033[2J\033[H");

  // Draw the invaders
  for (int i = 0; i < num_invaders; i++) {
    printf("\033[%d;%dH*", invaders[i].x, invaders[i].y);
  }

  // Draw the bullets
  for (int i = 0; i < num_bullets; i++) {
    printf("\033[%d;%dH^", bullets[i].x, bullets[i].y);
  }

  // Draw the lasers
  for (int i = 0; i < num_lasers; i++) {
    printf("\033[%d;%dH|", lasers[i].x, lasers[i].y);
  }

  // Draw the player
  printf("\033[%d;%dH[]", player_x, player_y);

  // Draw the score
  printf("\033[%d;%dHScore: %d", MAX_Y + 1, 0, player_score);

  // Draw the level
  printf("\033[%d;%d HLevel: %d", MAX_Y + 1, 10, level);

  // Draw the game over message
  if (game_over) {
    printf("\033[%d;%d HGame Over", MAX_Y + 1, 20);
  }
}

void update_game() {
  // Update the invaders
  for (int i = 0; i < num_invaders; i++) {
    // Move the invader
    invaders[i].x += invaders[i].dx;
    invaders[i].y += invaders[i].dy;

    // Check if the invader has hit the left or right wall
    if (invaders[i].x < 0 || invaders[i].x >= MAX_X) {
      invaders[i].dx *= -1;
    }

    // Check if the invader has hit the top wall
    if (invaders[i].y < 0) {
      invaders[i].dy *= -1;
    }

    // Check if the invader has hit the player
    if (invaders[i].x == player_x && invaders[i].y == player_y) {
      player_health--;
      invaders[i].health = 0;
    }

    // Check if the invader has been shot
    for (int j = 0; j < num_bullets; j++) {
      if (invaders[i].x == bullets[j].x && invaders[i].y == bullets[j].y) {
        invaders[i].health--;
        bullets[j].type = 0;
      }
    }

    // Check if the invader is dead
    if (invaders[i].health <= 0) {
      num_invaders--;
      for (int j = i; j < num_invaders; j++) {
        invaders[j] = invaders[j + 1];
      }
      player_score += 10;
    }
  }

  // Update the bullets
  for (int i = 0; i < num_bullets; i++) {
    // Move the bullet
    bullets[i].x += bullets[i].dx;
    bullets[i].y += bullets[i].dy;

    // Check if the bullet has hit the top wall
    if (bullets[i].y < 0) {
      bullets[i].type = 0;
    }

    // Check if the bullet has hit an invader
    for (int j = 0; j < num_invaders; j++) {
      if (bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
        invaders[j].health--;
        bullets[i].type = 0;
      }
    }
  }

  // Update the lasers
  for (int i = 0; i < num_lasers; i++) {
    // Move the laser
    lasers[i].x += lasers[i].dx;
    lasers[i].y += lasers[i].dy;

    // Check if the laser has hit the bottom wall
    if (lasers[i].y >= MAX_Y) {
      lasers[i].type = 0;
    }

    // Check if the laser has hit the player
    if (lasers[i].x == player_x && lasers[i].y == player_y) {
      player_health--;
      lasers[i].type = 0;
    }
  }

  // Check if the player has died
  if (player_health <= 0) {
    game_over = 1;
  }

  // Check if the player has won
  if (num_invaders == 0) {
    level++;
    initialize_game();
  }
}

void handle_input() {
  // Get the input from the user
  char input = getchar();

  // Check if the user wants to move left
  if (input == 'a') {
    player_x--;
  }

  // Check if the user wants to move right
  if (input == 'd') {
    player_x++;
  }

  // Check if the user wants to shoot
  if (input == ' ') {
    // Create a new bullet
    bullet new_bullet;
    new_bullet.x = player_x;
    new_bullet.y = player_y - 1;
    new_bullet.dx = 0;
    new_bullet.dy = -1;
    new_bullet.type = 1;

    // Add the new bullet to the array of bullets
    bullets[num_bullets] = new_bullet;
    num_bullets++;
  }
}

int main() {
  // Initialize the game
  initialize_game();

  // Main game loop
  while (!game_over) {
    // Draw the game
    draw_game();

    // Update the game
    update_game();

    // Handle the input
    handle_input();
  }

  // Print the game over message
  printf("\033[%d;%d HGame Over", MAX_Y + 1, 20);

  return 0;
}