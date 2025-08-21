//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

int main() {
  struct termios oldt, newt;
  int ch;
  int x = 0, y = 0;

  // Get the current terminal settings
  tcgetattr(STDIN_FILENO, &oldt);

  // Set the terminal to non-canonical mode
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  newt.c_cc[VMIN] = 1;
  newt.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  // Loop until the user presses 'q'
  while ((ch = getchar()) != 'q') {
    // Process the input key
    switch (ch) {
      case 'w':
        y++;
        break;
      case 's':
        y--;
        break;
      case 'a':
        x--;
        break;
      case 'd':
        x++;
        break;
    }

    // Clear the screen
    printf("\033[2J");

    // Display the vehicle's position
    printf("X: %d, Y: %d\n", x, y);
  }

  // Restore the original terminal settings
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return 0;
}