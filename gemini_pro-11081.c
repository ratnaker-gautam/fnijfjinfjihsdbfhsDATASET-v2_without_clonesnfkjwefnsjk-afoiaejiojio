//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 25
#define NUM_ENEMIES 5
#define SPEED 10

// Define the player's struct
typedef struct {
  int x, y;
  int health;
} Player;

// Define the enemy's struct
typedef struct {
  int x, y;
  int health;
  int speed;
} Enemy;

// Function to initialize the game
void init_game(Player *player, Enemy *enemies) {
  // Initialize the player
  player->x = WIDTH / 2;
  player->y = HEIGHT / 2;
  player->health = 100;

  // Initialize the enemies
  for (int i = 0; i < NUM_ENEMIES; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].health = 100;
    enemies[i].speed = SPEED;
  }
}

// Function to draw the game
void draw_game(Player *player, Enemy *enemies) {
  // Clear the screen
  system("clear");

  // Draw the player
  printf("Player: %c", '@');

  // Draw the enemies
  for (int i = 0; i < NUM_ENEMIES; i++) {
    printf("Enemy %d: %c", i, '#');
  }
}

// Function to update the game
void update_game(Player *player, Enemy *enemies) {
  // Get the player's input
  char input = getchar();

  // Move the player
  switch (input) {
    case 'w':
      player->y--;
      break;
    case 'a':
      player->x--;
      break;
    case 's':
      player->y++;
      break;
    case 'd':
      player->x++;
      break;
  }

  // Update the enemies
  for (int i = 0; i < NUM_ENEMIES; i++) {
    // Move the enemy towards the player
    if (enemies[i].x < player->x) {
      enemies[i].x++;
    } else if (enemies[i].x > player->x) {
      enemies[i].x--;
    }

    if (enemies[i].y < player->y) {
      enemies[i].y++;
    } else if (enemies[i].y > player->y) {
      enemies[i].y--;
    }

    // If the enemy touches the player, damage the player
    if (enemies[i].x == player->x && enemies[i].y == player->y) {
      player->health -= enemies[i].speed;
    }
  }
}

// Function to check if the game is over
int is_game_over(Player *player) {
  return player->health <= 0;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the player and enemies
  Player player;
  Enemy enemies[NUM_ENEMIES];

  // Initialize the game
  init_game(&player, enemies);

  // Main game loop
  while (!is_game_over(&player)) {
    // Draw the game
    draw_game(&player, enemies);

    // Update the game
    update_game(&player, enemies);

    // Sleep for a bit
    usleep(10000);
  }

  // Game over!
  printf("Game over!\n");

  return 0;
}