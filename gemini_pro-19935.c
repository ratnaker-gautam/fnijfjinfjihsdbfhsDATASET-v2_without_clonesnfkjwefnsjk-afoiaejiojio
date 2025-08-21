//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 24

// Vehicle dimensions
#define CAR_WIDTH 5
#define CAR_HEIGHT 3

// Map dimensions
#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// Character map
char map[MAP_WIDTH][MAP_HEIGHT];

// Vehicle position
int car_x, car_y;

// Vehicle direction
int car_dir;

// Speed
int speed;

// Initialize the map
void init_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      map[i][j] = ' ';
    }
  }
}

// Draw the car
void draw_car() {
  // Erase the car
  for (int i = car_x - CAR_WIDTH / 2; i <= car_x + CAR_WIDTH / 2; i++) {
    for (int j = car_y - CAR_HEIGHT / 2; j <= car_y + CAR_HEIGHT / 2; j++) {
      map[i][j] = ' ';
    }
  }

  // Draw the car
  for (int i = car_x - CAR_WIDTH / 2; i <= car_x + CAR_WIDTH / 2; i++) {
    map[i][car_y - CAR_HEIGHT / 2] = '-';
    map[i][car_y + CAR_HEIGHT / 2] = '-';
  }
  for (int j = car_y - CAR_HEIGHT / 2 + 1; j <= car_y + CAR_HEIGHT / 2 - 1; j++) {
    map[car_x - CAR_WIDTH / 2][j] = '|';
    map[car_x + CAR_WIDTH / 2][j] = '|';
  }
}

// Move the car
void move_car() {
  // Get the next position
  int next_x = car_x + speed * cos(car_dir);
  int next_y = car_y + speed * sin(car_dir);

  // Check if the next position is valid
  if (next_x >= 0 && next_x < MAP_WIDTH && next_y >= 0 && next_y < MAP_HEIGHT && map[next_x][next_y] != 'X') {
    // Update the car position
    car_x = next_x;
    car_y = next_y;
  }
}

// Turn the car
void turn_car(int dir) {
  car_dir += dir;
}

// Get a random number between min and max
int get_random(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Generate the map
void generate_map() {
  // Set the seed
  srand(time(NULL));

  // Generate the walls
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      if (i == 0 || i == MAP_WIDTH - 1 || j == 0 || j == MAP_HEIGHT - 1) {
        map[i][j] = 'X';
      } else {
        map[i][j] = get_random(0, 10) == 0 ? 'X' : ' ';
      }
    }
  }
}

// Print the map
void print_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the map
  init_map();

  // Generate the map
  generate_map();

  // Set the initial car position
  car_x = MAP_WIDTH / 2;
  car_y = MAP_HEIGHT / 2;

  // Set the initial car direction
  car_dir = 0;

  // Set the speed
  speed = 1;

  // Main loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the map
    print_map();

    // Draw the car
    draw_car();

    // Get the user input
    int key = getchar();

    // Exit the program if the user presses q
    if (key == 'q') {
      break;
    }

    // Turn the car if the user presses the left or right arrow keys
    if (key == 'a') {
      turn_car(-0.1);
    } else if (key == 'd') {
      turn_car(0.1);
    }

    // Move the car if the user presses the up arrow key
    if (key == 'w') {
      move_car();
    }
  }

  return 0;
}