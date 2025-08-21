//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Function to set the terminal to raw mode
void set_raw_mode() {
  struct termios termios;
  tcgetattr(STDIN_FILENO, &termios);
  termios.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &termios);
}

// Function to restore the terminal to normal mode
void restore_normal_mode() {
  struct termios termios;
  tcgetattr(STDIN_FILENO, &termios);
  termios.c_lflag |= (ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &termios);
}

// Function to read a single character from the terminal without waiting for a newline
char get_char() {
  char c;
  read(STDIN_FILENO, &c, 1);
  return c;
}

// Function to drive the car forward
void forward() {
  printf("Driving forward\n");
}

// Function to drive the car backward
void backward() {
  printf("Driving backward\n");
}

// Function to turn the car left
void turn_left() {
  printf("Turning left\n");
}

// Function to turn the car right
void turn_right() {
  printf("Turning right\n");
}

// Function to stop the car
void stop() {
  printf("Stopping\n");
}

// Main function
int main() {
  set_raw_mode();

  while (1) {
    char c = get_char();

    switch (c) {
      case 'w':
        forward();
        break;
      case 's':
        backward();
        break;
      case 'a':
        turn_left();
        break;
      case 'd':
        turn_right();
        break;
      case 'q':
        stop();
        break;
      case 'x':
        exit(0);
        break;
      default:
        printf("Invalid command\n");
        break;
    }
  }

  restore_normal_mode();
  return 0;
}