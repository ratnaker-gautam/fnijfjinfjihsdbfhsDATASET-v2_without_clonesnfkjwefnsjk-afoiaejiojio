//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
  int state = RED;
  int timer = 0;

  srand(time(NULL));

  while (1) {
    switch (state) {
      case RED:
        printf("Red light is on\n");
        printf("Timer: %d\n", timer);
        if (timer > 5) {
          timer = 0;
          if (rand() % 2 == 0) {
            state = GREEN;
          } else {
            state = YELLOW;
          }
        }
        break;

      case YELLOW:
        printf("Yellow light is on\n");
        printf("Timer: %d\n", timer);
        if (timer > 2) {
          timer = 0;
          state = GREEN;
        }
        break;

      case GREEN:
        printf("Green light is on\n");
        printf("Timer: %d\n", timer);
        if (timer > 5) {
          timer = 0;
          state = RED;
        }
        break;
    }

    timer++;
    sleep(1);
  }

  return 0;
}