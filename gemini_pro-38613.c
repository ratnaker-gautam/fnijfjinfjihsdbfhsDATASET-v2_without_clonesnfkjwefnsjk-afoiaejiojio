//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/time.h>

#define SPEED 50
#define TURNRATE 10
#define MAX_SPEED 100
#define MAX_TURNRATE 50

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT 'q'

int main() {
  // Initialize the terminal.
  struct termios old_term, new_term;
  tcgetattr(STDIN_FILENO, &old_term);
  new_term = old_term;
  new_term.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

  // Initialize the vehicle.
  int speed = 0;
  int turnrate = 0;

  // Main loop.
  while (1) {
    // Get the input.
    char key = getchar();

    // Update the speed and turnrate.
    switch (key) {
      case KEY_UP:
        speed += SPEED;
        if (speed > MAX_SPEED) {
          speed = MAX_SPEED;
        }
        break;
      case KEY_DOWN:
        speed -= SPEED;
        if (speed < 0) {
          speed = 0;
        }
        break;
      case KEY_LEFT:
        turnrate += TURNRATE;
        if (turnrate > MAX_TURNRATE) {
          turnrate = MAX_TURNRATE;
        }
        break;
      case KEY_RIGHT:
        turnrate -= TURNRATE;
        if (turnrate < -MAX_TURNRATE) {
          turnrate = -MAX_TURNRATE;
        }
        break;
      case KEY_QUIT:
        tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
        exit(0);
        break;
    }

    // Update the vehicle's position.
    int x = 0;
    int y = 0;
    x += speed * cos(turnrate);
    y += speed * sin(turnrate);

    // Print the vehicle's position.
    printf("(%d, %d)\n", x, y);
  }

  return 0;
}