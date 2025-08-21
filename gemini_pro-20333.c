//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define ESC 27

struct termios old;

void disable_raw_mode() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &old);
}

void enable_raw_mode() {
  struct termios raw;
  tcgetattr(STDIN_FILENO, &raw);
  old = raw;
  cfmakeraw(&raw);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
  atexit(disable_raw_mode);
}

int main() {
  enable_raw_mode();

  int x = 0, y = 0;
  char input;

  while (read(STDIN_FILENO, &input, 1) == 1) {
    switch (input) {
      case 'w':
        y--;
        break;
      case 's':
        y++;
        break;
      case 'a':
        x--;
        break;
      case 'd':
        x++;
        break;
      case ESC:
        disable_raw_mode();
        exit(0);
    }

    printf("\033[%d;%dH(%d, %d)\n", y + 1, x + 1, x, y);
  }

  return 0;
}