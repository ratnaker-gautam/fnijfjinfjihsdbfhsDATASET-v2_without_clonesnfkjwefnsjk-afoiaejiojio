//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>

#define KEY_UP 65
#define KEY_DOWN 66
#define KEY_LEFT 68
#define KEY_RIGHT 67

struct RCVehicle {
  int x;
  int y;
  int angle;
};

void move_forward(struct RCVehicle *vehicle) {
  vehicle->y++;
}

void move_backward(struct RCVehicle *vehicle) {
  vehicle->y--;
}

void turn_left(struct RCVehicle *vehicle) {
  vehicle->angle--;
}

void turn_right(struct RCVehicle *vehicle) {
  vehicle->angle++;
}

void print_vehicle(struct RCVehicle *vehicle) {
  printf("Vehicle: x = %d, y = %d, angle = %d\n", vehicle->x, vehicle->y, vehicle->angle);
}

int main() {
  struct RCVehicle vehicle;
  memset(&vehicle, 0, sizeof(vehicle));

  // Set up the terminal to read single characters at a time
  struct termios old_term, new_term;
  tcgetattr(STDIN_FILENO, &old_term);
  new_term = old_term;
  new_term.c_lflag &= ~ICANON;
  new_term.c_lflag &= ~ECHO;
  tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

  while (1) {
    // Read a character from the terminal
    char key = getchar();

    // Handle the key press
    switch (key) {
      case KEY_UP:
        move_forward(&vehicle);
        break;
      case KEY_DOWN:
        move_backward(&vehicle);
        break;
      case KEY_LEFT:
        turn_left(&vehicle);
        break;
      case KEY_RIGHT:
        turn_right(&vehicle);
        break;
      default:
        // Ignore any other keys
        break;
    }

    // Print the vehicle's position
    print_vehicle(&vehicle);
  }

  // Reset the terminal to its original settings
  tcsetattr(STDIN_FILENO, TCSANOW, &old_term);

  return 0;
}