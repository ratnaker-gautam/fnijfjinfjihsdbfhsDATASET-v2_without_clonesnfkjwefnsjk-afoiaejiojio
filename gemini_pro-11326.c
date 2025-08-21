//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: futuristic
#include <stdio.h>
#include <stdbool.h>

#define ASTEROID_FIELD_SIZE 10
#define SHIP_SPEED 5
#define ASTEROID_SPEED 2

typedef struct {
  int x;
  int y;
} Vector2D;

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} Direction;

typedef struct {
  Vector2D position;
  Direction direction;
} Ship;

typedef struct {
  Vector2D position;
  Vector2D velocity;
} Asteroid;

void move_ship(Ship *ship, Direction direction) {
  switch (direction) {
    case UP:
      ship->position.y += SHIP_SPEED;
      break;
    case DOWN:
      ship->position.y -= SHIP_SPEED;
      break;
    case LEFT:
      ship->position.x -= SHIP_SPEED;
      break;
    case RIGHT:
      ship->position.x += SHIP_SPEED;
      break;
  }
}

void move_asteroid(Asteroid *asteroid) {
  asteroid->position.x += asteroid->velocity.x * ASTEROID_SPEED;
  asteroid->position.y += asteroid->velocity.y * ASTEROID_SPEED;
}

void generate_asteroids(Asteroid *asteroids, int num_asteroids) {
  for (int i = 0; i < num_asteroids; i++) {
    asteroids[i].position.x = rand() % ASTEROID_FIELD_SIZE;
    asteroids[i].position.y = rand() % ASTEROID_FIELD_SIZE;
    asteroids[i].velocity.x = rand() % 3 - 1;
    asteroids[i].velocity.y = rand() % 3 - 1;
  }
}

void draw_screen(Ship *ship, Asteroid *asteroids, int num_asteroids) {
  for (int i = 0; i < ASTEROID_FIELD_SIZE; i++) {
    for (int j = 0; j < ASTEROID_FIELD_SIZE; j++) {
      bool is_ship = ship->position.x == i && ship->position.y == j;
      bool is_asteroid = false;
      for (int k = 0; k < num_asteroids; k++) {
        if (asteroids[k].position.x == i && asteroids[k].position.y == j) {
          is_asteroid = true;
          break;
        }
      }
      if (is_ship) {
        printf("@");
      } else if (is_asteroid) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  Ship ship = {
    .position = {
      .x = ASTEROID_FIELD_SIZE / 2,
      .y = ASTEROID_FIELD_SIZE / 2
    },
    .direction = UP
  };

  Asteroid asteroids[10];
  generate_asteroids(asteroids, 10);

  while (true) {
    // Get input from the user.
    char input = getchar();

    // Move the ship based on the input.
    switch (input) {
      case 'w':
        move_ship(&ship, UP);
        break;
      case 's':
        move_ship(&ship, DOWN);
        break;
      case 'a':
        move_ship(&ship, LEFT);
        break;
      case 'd':
        move_ship(&ship, RIGHT);
        break;
      case 'q':
        return 0;
    }

    // Move the asteroids.
    for (int i = 0; i < 10; i++) {
      move_asteroid(&asteroids[i]);
    }

    // Draw the screen.
    draw_screen(&ship, asteroids, 10);
  }

  return 0;
}