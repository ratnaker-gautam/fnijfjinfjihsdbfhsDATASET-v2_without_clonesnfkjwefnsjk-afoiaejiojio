//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// Player's ship
typedef struct {
  int x, y;
  char symbol;
} Ship;

// Enemy's ship
typedef struct {
  int x, y;
  char symbol;
  int speed;
} Enemy;

// Function to initialize the player's ship
void init_ship(Ship *ship) {
  ship->x = SCREEN_WIDTH / 2;
  ship->y = SCREEN_HEIGHT - 1;
  ship->symbol = '^';
}

// Function to initialize the enemy's ship
void init_enemy(Enemy *enemy) {
  enemy->x = rand() % SCREEN_WIDTH;
  enemy->y = 0;
  enemy->symbol = 'v';
  enemy->speed = 1;
}

// Function to draw the game screen
void draw_screen(Ship *ship, Enemy *enemy) {
  for (int i = 0; i < SCREEN_HEIGHT; i++) {
    for (int j = 0; j < SCREEN_WIDTH; j++) {
      if (i == ship->y && j == ship->x) {
        printf("%c", ship->symbol);
      } else if (i == enemy->y && j == enemy->x) {
        printf("%c", enemy->symbol);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to move the player's ship
void move_ship(Ship *ship, int dx, int dy) {
  ship->x += dx;
  ship->y += dy;

  // Keep the ship within the screen boundaries
  if (ship->x < 0) {
    ship->x = 0;
  } else if (ship->x >= SCREEN_WIDTH) {
    ship->x = SCREEN_WIDTH - 1;
  }
  if (ship->y < 0) {
    ship->y = 0;
  } else if (ship->y >= SCREEN_HEIGHT) {
    ship->y = SCREEN_HEIGHT - 1;
  }
}

// Function to move the enemy's ship
void move_enemy(Enemy *enemy) {
  enemy->y += enemy->speed;

  // If the enemy's ship reaches the bottom of the screen, reset its position
  if (enemy->y >= SCREEN_HEIGHT) {
    enemy->y = 0;
    enemy->x = rand() % SCREEN_WIDTH;
  }
}

// Function to check if the player's ship has collided with the enemy's ship
int check_collision(Ship *ship, Enemy *enemy) {
  return ship->x == enemy->x && ship->y == enemy->y;
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the player's ship
  Ship ship;
  init_ship(&ship);

  // Initialize the enemy's ship
  Enemy enemy;
  init_enemy(&enemy);

  // Main game loop
  while (1) {
    // Draw the game screen
    draw_screen(&ship, &enemy);

    // Get the player's input
    int dx = 0, dy = 0;
    switch (getchar()) {
      case 'w':
        dy = -1;
        break;
      case 's':
        dy = 1;
        break;
      case 'a':
        dx = -1;
        break;
      case 'd':
        dx = 1;
        break;
      case 'q':
        return 0;
    }

    // Move the player's ship
    move_ship(&ship, dx, dy);

    // Move the enemy's ship
    move_enemy(&enemy);

    // Check if the player's ship has collided with the enemy's ship
    if (check_collision(&ship, &enemy)) {
      // Game over!
      printf("Game over!\n");
      return 0;
    }
  }

  return 0;
}