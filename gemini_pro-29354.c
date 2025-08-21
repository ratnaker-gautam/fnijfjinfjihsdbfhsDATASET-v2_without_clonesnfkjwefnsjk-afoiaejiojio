//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

volatile int color = RED;
volatile int running = 1;

void cleanup(int signal) {
  running = 0;
}

void set_color(int new_color) {
  if (new_color < RED || new_color > GREEN) {
    return;
  }
  color = new_color;
  printf("Color: ");
  switch (color) {
    case RED:
      printf("RED");
      break;
    case YELLOW:
      printf("YELLOW");
      break;
    case GREEN:
      printf("GREEN");
      break;
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  signal(SIGINT, cleanup);

  while (running) {
    int duration = rand() % 10 + 1;
    set_color(color);
    sleep(duration);

    if (color == RED) {
      set_color(GREEN);
    } else if (color == YELLOW) {
      set_color(RED);
    } else if (color == GREEN) {
      set_color(YELLOW);
    }
  }

  return 0;
}