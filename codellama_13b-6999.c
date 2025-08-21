//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  // Define the traffic light colors
  enum TrafficLightColor { RED, YELLOW, GREEN };

  // Define the traffic light struct
  struct TrafficLight {
    int id;
    enum TrafficLightColor color;
    int duration;
    int current_duration;
    int next_change;
  };

  // Function to update the traffic light
  void update_traffic_light(struct TrafficLight *light) {
    // If the current duration is greater than the next change, change the color
    if (light->current_duration >= light->next_change) {
      switch (light->color) {
        case RED:
          light->color = YELLOW;
          light->current_duration = 0;
          light->next_change = rand() % 10 + 1;
          break;
        case YELLOW:
          light->color = GREEN;
          light->current_duration = 0;
          light->next_change = rand() % 10 + 1;
          break;
        case GREEN:
          light->color = RED;
          light->current_duration = 0;
          light->next_change = rand() % 10 + 1;
          break;
      }
    }

    // Increment the current duration
    light->current_duration++;
  }

  int main(void) {
    // Create an array of traffic lights
    struct TrafficLight lights[3] = {
      {1, RED, 0, 0, 0},
      {2, YELLOW, 0, 0, 0},
      {3, GREEN, 0, 0, 0}
    };

    // Update the traffic lights
    for (int i = 0; i < 3; i++) {
      update_traffic_light(&lights[i]);
    }

    // Print the traffic light colors
    for (int i = 0; i < 3; i++) {
      printf("%d: %s\n", lights[i].id, lights[i].color == RED ? "RED" : lights[i].color == YELLOW ? "YELLOW" : "GREEN");
    }

    return 0;
  }