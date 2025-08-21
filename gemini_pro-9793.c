//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Screen dimensions
#define SCREEN_WIDTH  80
#define SCREEN_HEIGHT 25

// Player's ship dimensions
#define SHIP_WIDTH  5
#define SHIP_HEIGHT 3

// Invader dimensions
#define INVADER_WIDTH  3
#define INVADER_HEIGHT 3

// Number of invaders
#define NUM_INVADERS 50

// Speed of the game
#define SPEED 100000

// Threading
pthread_mutex_t lock;
int game_over = 0;

// Data structures
typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  int direction;
} Invader;

typedef struct {
  Point pos;
} Ship;

// Functions
void init_game(Invader invaders[], Ship *ship);
void draw_game(Invader invaders[], Ship *ship);
void move_invaders(Invader invaders[]);
void move_ship(Ship *ship, int direction);
void check_collisions(Invader invaders[], Ship *ship);

int main() {
  // Initialize the game
  Invader invaders[NUM_INVADERS];
  Ship ship;
  init_game(invaders, &ship);

  // Create a mutex lock
  pthread_mutex_init(&lock, NULL);

  // Create a thread for the invaders
  pthread_t invader_thread;
  pthread_create(&invader_thread, NULL, (void *)move_invaders, invaders);

  // Create a thread for the ship
  pthread_t ship_thread;
  pthread_create(&ship_thread, NULL, (void *)move_ship, &ship);

  // Main game loop
  while (!game_over) {
    // Draw the game
    pthread_mutex_lock(&lock);
    draw_game(invaders, &ship);
    pthread_mutex_unlock(&lock);

    // Check for collisions
    check_collisions(invaders, &ship);

    // Sleep for a bit
    usleep(SPEED);
  }

  // Destroy the mutex lock
  pthread_mutex_destroy(&lock);

  return 0;
}

void init_game(Invader invaders[], Ship *ship) {
  // Initialize the invaders
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].pos.x = rand() % (SCREEN_WIDTH - INVADER_WIDTH);
    invaders[i].pos.y = rand() % (SCREEN_HEIGHT - INVADER_HEIGHT);
    invaders[i].direction = 1;
  }

  // Initialize the ship
  ship->pos.x = SCREEN_WIDTH / 2 - SHIP_WIDTH / 2;
  ship->pos.y = SCREEN_HEIGHT - SHIP_HEIGHT;
}

void draw_game(Invader invaders[], Ship *ship) {
  // Clear the screen
  printf("\033[2J");

  // Draw the invaders
  for (int i = 0; i < NUM_INVADERS; i++) {
    printf("\033[%d;%dH", invaders[i].pos.y, invaders[i].pos.x);
    printf("👾");
  }

  // Draw the ship
  printf("\033[%d;%dH", ship->pos.y, ship->pos.x);
  printf("🚀");
}

void move_invaders(Invader invaders[]) {
  while (!game_over) {
    pthread_mutex_lock(&lock);

    // Move the invaders
    for (int i = 0; i < NUM_INVADERS; i++) {
      invaders[i].pos.x += invaders[i].direction;

      // Check if the invader has hit the edge of the screen
      if (invaders[i].pos.x == 0 || invaders[i].pos.x == SCREEN_WIDTH - INVADER_WIDTH) {
        invaders[i].direction *= -1;
      }
    }

    pthread_mutex_unlock(&lock);

    // Sleep for a bit
    usleep(SPEED);
  }
}

void move_ship(Ship *ship, int direction) {
  while (!game_over) {
    pthread_mutex_lock(&lock);

    // Move the ship
    ship->pos.x += direction;

    // Check if the ship has hit the edge of the screen
    if (ship->pos.x == 0 || ship->pos.x == SCREEN_WIDTH - SHIP_WIDTH) {
      ship->pos.x -= direction;
    }

    pthread_mutex_unlock(&lock);

    // Sleep for a bit
    usleep(SPEED);
  }
}

void check_collisions(Invader invaders[], Ship *ship) {
  for (int i = 0; i < NUM_INVADERS; i++) {
    if (invaders[i].pos.x == ship->pos.x && invaders[i].pos.y == ship->pos.y) {
      game_over = 1;
    }
  }
}