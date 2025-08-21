//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's positions
int x = 0, y = 0;

// Robot's heading
int heading = 0; // 0: North, 1: East, 2: South, 3: West

// Robot's sensors
int sensors[4]; // 0: Front, 1: Right, 2: Back, 3: Left

// Move the robot forward
void move_forward() {
  switch (heading) {
    case 0:
      y++;
      break;
    case 1:
      x++;
      break;
    case 2:
      y--;
      break;
    case 3:
      x--;
      break;
  }
}

// Turn the robot left
void turn_left() {
  heading = (heading + 1) % 4;
}

// Turn the robot right
void turn_right() {
  heading = (heading - 1) % 4;
}

// Read the robot's sensors
void read_sensors() {
  // Get the front sensor reading
  sensors[0] = rand() % 2;

  // Get the right sensor reading
  sensors[1] = rand() % 2;

  // Get the back sensor reading
  sensors[2] = rand() % 2;

  // Get the left sensor reading
  sensors[3] = rand() % 2;
}

// Print the robot's status
void print_status() {
  printf("Position: (%d, %d)\n", x, y);
  printf("Heading: %d\n", heading);
  printf("Sensors: [");
  for (int i = 0; i < 4; i++) {
    printf("%d", sensors[i]);
    if (i < 3) {
      printf(", ");
    }
  }
  printf("]\n");
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Repeat until the robot hits a wall
  while (1) {
    // Read the robot's sensors
    read_sensors();

    // Print the robot's status
    print_status();

    // If the front sensor is clear, move forward
    if (sensors[0] == 0) {
      move_forward();
    } else {
      // If the left sensor is clear, turn left
      if (sensors[3] == 0) {
        turn_left();
      }
      // Otherwise, turn right
      else {
        turn_right();
      }
    }
  }

  return 0;
}