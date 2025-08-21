//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: brave
// Intersection of Courage and Curiosity

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

typedef enum {
  NORTH_SOUTH,
  EAST_WEST
} Direction;

int main() {
  int sleep_time = 0;
  int current_direction = NORTH_SOUTH;
  int current_light = GREEN;
  int time_in_current_light = 0;
  int max_time_in_light = 5;
  srand(time(NULL));

  while (1) {
    if (current_light == GREEN) {
      time_in_current_light++;
      if (time_in_current_light >= max_time_in_light) {
        current_light = YELLOW;
        time_in_current_light = 0;
        printf("Flashing yellow light. Proceed with caution! \n");
        sleep(1);
      }
    } else if (current_light == YELLOW) {
      time_in_current_light++;
      if (time_in_current_light >= 2) {
        if (current_direction == NORTH_SOUTH) {
          current_direction = EAST_WEST;
          printf("Green light for East-West traffic! \n");
        } else {
          current_direction = NORTH_SOUTH;
          printf("Green light for North-South traffic! \n");
        }
        current_light = GREEN;
        time_in_current_light = 0;
        sleep(1);
      }
    } else {
      time_in_current_light++;
      if (time_in_current_light >= max_time_in_light) {
        current_light = GREEN;
        time_in_current_light = 0;
        if (current_direction == NORTH_SOUTH) {
          printf("Green light for North-South traffic! \n");
        } else {
          printf("Green light for East-West traffic! \n");
        }
        sleep(1);
      }
    }

    // Dynamically adjust the sleep time to create a more realistic traffic flow
    sleep_time = rand() % 4 + 1;
    sleep(sleep_time);
  }

  return 0;
}