//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef enum {
  RED,
  GREEN,
  YELLOW
} traffic_light_color_t;

const int traffic_light_durations[3] = {
  120,
  60,
  10
};

typedef struct {
  traffic_light_color_t color;
  int duration;
} traffic_light_state_t;

typedef struct {
  traffic_light_state_t states[3];
  int current_state_index;
} traffic_light_controller_t;

void traffic_light_controller_init(traffic_light_controller_t *controller) {
  for (int i = 0; i < 3; i++) {
    controller->states[i].color = (traffic_light_color_t)i;
    controller->states[i].duration = traffic_light_durations[i];
  }

  controller->current_state_index = 0;
}

void traffic_light_controller_tick(traffic_light_controller_t *controller) {
  traffic_light_state_t *current_state = &controller->states[controller->current_state_index];

  if (current_state->duration > 0) {
    current_state->duration--;
  } else {
    controller->current_state_index = (controller->current_state_index + 1) % 3;
  }
}

traffic_light_color_t traffic_light_controller_get_current_color(traffic_light_controller_t *controller) {
  return controller->states[controller->current_state_index].color;
}

int main() {
  traffic_light_controller_t controller;

  traffic_light_controller_init(&controller);

  while (1) {
    traffic_light_controller_tick(&controller);

    printf("Current color: %d\n", traffic_light_controller_get_current_color(&controller));
  }

  return 0;
}