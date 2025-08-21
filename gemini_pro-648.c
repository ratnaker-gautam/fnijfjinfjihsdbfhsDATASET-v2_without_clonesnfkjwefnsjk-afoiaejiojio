//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_COMMANDS 10

typedef struct {
  char *name;
  void (*function)(void);
} command_t;

static void list_commands(void);
static void take_off(void);
static void land(void);
static void move_forward(void);
static void move_backward(void);
static void move_left(void);
static void move_right(void);
static void rotate_left(void);
static void rotate_right(void);
static void flip(void);

static command_t commands[] = {
  { "list_commands", list_commands },
  { "take_off", take_off },
  { "land", land },
  { "move_forward", move_forward },
  { "move_backward", move_backward },
  { "move_left", move_left },
  { "move_right", move_right },
  { "rotate_left", rotate_left },
  { "rotate_right", rotate_right },
  { "flip", flip },
};

int main(int argc, char *argv[]) {
  char buffer[100];
  int i;

  printf("Drone Remote Control\n");

  while (1) {
    printf("> ");
    fgets(buffer, sizeof(buffer), stdin);

    for (i = 0; i < MAX_COMMANDS; i++) {
      if (strcmp(buffer, commands[i].name) == 0) {
        commands[i].function();
        break;
      }
    }

    if (i == MAX_COMMANDS) {
      printf("Unknown command: %s\n", buffer);
    }
  }

  return 0;
}

static void list_commands(void) {
  int i;

  printf("Available commands:\n");
  for (i = 0; i < MAX_COMMANDS; i++) {
    printf("  %s\n", commands[i].name);
  }
}

static void take_off(void) {
  printf("Taking off...\n");
}

static void land(void) {
  printf("Landing...\n");
}

static void move_forward(void) {
  printf("Moving forward...\n");
}

static void move_backward(void) {
  printf("Moving backward...\n");
}

static void move_left(void) {
  printf("Moving left...\n");
}

static void move_right(void) {
  printf("Moving right...\n");
}

static void rotate_left(void) {
  printf("Rotating left...\n");
}

static void rotate_right(void) {
  printf("Rotating right...\n");
}

static void flip(void) {
  printf("Flipping...\n");
}