//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define MAX_CMD_LENGTH 100

typedef struct {
  int x;
  int y;
} point;

typedef struct {
  char *name;
  point pos;
  int speed;
  int direction;
} vehicle;

void move_vehicle(vehicle *v, int dx, int dy) {
  v->pos.x += dx;
  v->pos.y += dy;
}

void turn_vehicle(vehicle *v, int direction) {
  v->direction = direction;
}

void accelerate_vehicle(vehicle *v, int speed) {
  v->speed = speed;
}

void print_vehicle(vehicle *v) {
  printf("%s (%d, %d) %d %d\n", v->name, v->pos.x, v->pos.y, v->speed, v->direction);
}

int main() {
  char cmd[MAX_CMD_LENGTH];
  int running = 1;

  // Create a vehicle
  vehicle v = {
    .name = "RC Car",
    .pos = { .x = 0, .y = 0 },
    .speed = 0,
    .direction = 0
  };

  // Set up the terminal for non-blocking input
  struct termios old_term, new_term;
  tcgetattr(0, &old_term);
  new_term = old_term;
  new_term.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(0, TCSANOW, &new_term);

  // Main loop
  while (running) {
    // Read a command from the user
    if (read(0, cmd, MAX_CMD_LENGTH) > 0) {
      // Parse the command
      char *cmd_name = strtok(cmd, " ");
      char *cmd_arg = strtok(NULL, " ");

      // Execute the command
      if (!strcmp(cmd_name, "move")) {
        move_vehicle(&v, atoi(cmd_arg), atoi(strtok(NULL, " ")));
      } else if (!strcmp(cmd_name, "turn")) {
        turn_vehicle(&v, atoi(cmd_arg));
      } else if (!strcmp(cmd_name, "accelerate")) {
        accelerate_vehicle(&v, atoi(cmd_arg));
      } else if (!strcmp(cmd_name, "quit")) {
        running = 0;
      }
    }

    // Print the vehicle's status
    print_vehicle(&v);
  }

  // Restore the terminal settings
  tcsetattr(0, TCSANOW, &old_term);

  return 0;
}