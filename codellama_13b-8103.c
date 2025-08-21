//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TIMEOUT 10 // seconds
#define RED_TIME 5 // seconds
#define GREEN_TIME 5 // seconds
#define YELLOW_TIME 2 // seconds

int main() {
  int timeout = 0;
  int red_time = 0;
  int green_time = 0;
  int yellow_time = 0;
  int current_state = 0;

  while (1) {
    timeout++;

    if (timeout >= TIMEOUT) {
      timeout = 0;
      red_time++;

      if (red_time >= RED_TIME) {
        red_time = 0;
        green_time++;

        if (green_time >= GREEN_TIME) {
          green_time = 0;
          yellow_time++;

          if (yellow_time >= YELLOW_TIME) {
            yellow_time = 0;
            current_state++;
          }
        }
      }
    }

    switch (current_state) {
      case 0:
        // RED
        printf("Red\n");
        break;
      case 1:
        // GREEN
        printf("Green\n");
        break;
      case 2:
        // YELLOW
        printf("Yellow\n");
        break;
      default:
        break;
    }

    sleep(1);
  }

  return 0;
}