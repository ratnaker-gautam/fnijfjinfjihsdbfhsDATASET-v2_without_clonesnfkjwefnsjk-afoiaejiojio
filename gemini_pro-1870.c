//GEMINI-pro DATASET v1.0 Category: Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global constants
#define WIDTH 80
#define HEIGHT 25
#define PLAYER_CHAR '@'
#define ENEMY_CHAR 'X'
#define TREASURE_CHAR '$'

// Global variables
int player_x, player_y;
int enemy_x, enemy_y;
int treasure_x, treasure_y;
char map[HEIGHT][WIDTH];

// Function prototypes
void initialize_game();
void draw_map();
void move_player();
void move_enemy();
void check_collisions();
void print_score();

int main() {
  // Initialize the game
  srand(time(NULL));
  initialize_game();

  // Game loop
  while (1) {
    // Draw the map
    draw_map();

    // Move the player
    move_player();

    // Move the enemy
    move_enemy();

    // Check for collisions
    check_collisions();

    // Print the score
    print_score();
  }

  return 0;
}

void initialize_game() {
  // Initialize the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      map[i][j] = ' ';
    }
  }

  // Place the player in the center of the map
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;
  map[player_y][player_x] = PLAYER_CHAR;

  // Place the enemy in a random location on the map
  enemy_x = rand() % WIDTH;
  enemy_y = rand() % HEIGHT;
  map[enemy_y][enemy_x] = ENEMY_CHAR;

  // Place the treasure in a random location on the map
  treasure_x = rand() % WIDTH;
  treasure_y = rand() % HEIGHT;
  map[treasure_y][treasure_x] = TREASURE_CHAR;
}

void draw_map() {
  // Clear the screen
  printf("\033[2J");

  // Print the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

void move_player() {
  // Get the player's input
  char input = getchar();

  // Move the player up
  if (input == 'w' && player_y > 0) {
    map[player_y][player_x] = ' ';
    player_y--;
    map[player_y][player_x] = PLAYER_CHAR;
  }

  // Move the player down
  else if (input == 's' && player_y < HEIGHT - 1) {
    map[player_y][player_x] = ' ';
    player_y++;
    map[player_y][player_x] = PLAYER_CHAR;
  }

  // Move the player left
  else if (input == 'a' && player_x > 0) {
    map[player_y][player_x] = ' ';
    player_x--;
    map[player_y][player_x] = PLAYER_CHAR;
  }

  // Move the player right
  else if (input == 'd' && player_x < WIDTH - 1) {
    map[player_y][player_x] = ' ';
    player_x++;
    map[player_y][player_x] = PLAYER_CHAR;
  }
}

void move_enemy() {
  // Move the enemy towards the player
  if (enemy_y > player_y) {
    enemy_y--;
  } else if (enemy_y < player_y) {
    enemy_y++;
  }

  if (enemy_x > player_x) {
    enemy_x--;
  } else if (enemy_x < player_x) {
    enemy_x++;
  }

  // Update the enemy's position on the map
  map[enemy_y][enemy_x] = ENEMY_CHAR;
}

void check_collisions() {
  // Check if the player has collided with the enemy
  if (player_x == enemy_x && player_y == enemy_y) {
    printf("You have been caught by the enemy! Game over!\n");
    exit(0);
  }

  // Check if the player has collided with the treasure
  if (player_x == treasure_x && player_y == treasure_y) {
    printf("You have found the treasure! You win!\n");
    exit(0);
  }
}

void print_score() {
  // Print the player's score
  printf("Score: %d\n", player_x + player_y);
}