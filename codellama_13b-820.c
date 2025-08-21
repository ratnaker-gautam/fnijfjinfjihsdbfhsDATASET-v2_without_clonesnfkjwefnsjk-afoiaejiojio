//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>
  #include <sys/wait.h>
  #include <unistd.h>

  enum state {RED, GREEN, YELLOW};
  enum direction {NORTH, SOUTH, EAST, WEST};

  int main() {
    srand(time(NULL));
    int state = RED;
    int direction = NORTH;
    int light_delay = 10;

    while (1) {
      switch (state) {
        case RED:
          printf("Red\n");
          sleep(light_delay);
          state = GREEN;
          break;
        case GREEN:
          printf("Green\n");
          sleep(light_delay);
          state = YELLOW;
          break;
        case YELLOW:
          printf("Yellow\n");
          sleep(light_delay);
          state = RED;
          break;
      }

      switch (direction) {
        case NORTH:
          direction = SOUTH;
          break;
        case SOUTH:
          direction = EAST;
          break;
        case EAST:
          direction = WEST;
          break;
        case WEST:
          direction = NORTH;
          break;
      }
    }

    return 0;
  }