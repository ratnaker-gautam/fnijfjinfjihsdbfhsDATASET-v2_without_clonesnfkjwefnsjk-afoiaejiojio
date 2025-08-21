//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
  #include <stdlib.h>
  #include <unistd.h>

  // Define the state of the traffic light
  enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
  };

  // Define the traffic light controller
  struct traffic_light_controller {
    enum traffic_light_state current_state;
    int timer;
    int cycle_time;
  };

  // Initialize the traffic light controller
  void traffic_light_init(struct traffic_light_controller *controller) {
    controller->current_state = RED;
    controller->timer = 0;
    controller->cycle_time = 5; // 5 seconds
  }

  // Update the traffic light state
  void traffic_light_update(struct traffic_light_controller *controller) {
    switch (controller->current_state) {
      case RED:
        printf("Red light\n");
        controller->timer++;
        if (controller->timer >= controller->cycle_time) {
          controller->current_state = YELLOW;
          controller->timer = 0;
        }
        break;
      case YELLOW:
        printf("Yellow light\n");
        controller->timer++;
        if (controller->timer >= controller->cycle_time) {
          controller->current_state = GREEN;
          controller->timer = 0;
        }
        break;
      case GREEN:
        printf("Green light\n");
        controller->timer++;
        if (controller->timer >= controller->cycle_time) {
          controller->current_state = RED;
          controller->timer = 0;
        }
        break;
    }
  }

  int main() {
    struct traffic_light_controller controller;
    traffic_light_init(&controller);

    while (1) {
      traffic_light_update(&controller);
      sleep(1);
    }

    return 0;
  }