//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

#define KEYCODE_UP 0x41
#define KEYCODE_DOWN 0x42
#define KEYCODE_LEFT 0x44
#define KEYCODE_RIGHT 0x43

int main(void) {
  struct termios old_term, new_term;
  int ch;

  // Get the current terminal settings.
  tcgetattr(0, &old_term);

  // Copy the current terminal settings into the new settings.
  new_term = old_term;

  // Set the new terminal settings.
  new_term.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(0, TCSANOW, &new_term);

  // Main loop.
  while (1) {
    // Get a character from the keyboard.
    ch = getchar();

    // Process the character.
    switch (ch) {
      case KEYCODE_UP:
        printf("Moving forward.\n");
        break;
      case KEYCODE_DOWN:
        printf("Moving backward.\n");
        break;
      case KEYCODE_LEFT:
        printf("Turning left.\n");
        break;
      case KEYCODE_RIGHT:
        printf("Turning right.\n");
        break;
      default:
        printf("Unknown character '%c'.\n", ch);
        break;
    }

    // Sleep for a short period of time.
    usleep(100000);
  }

  // Restore the old terminal settings.
  tcsetattr(0, TCSANOW, &old_term);

  return 0;
}