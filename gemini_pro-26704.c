//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>  // for sleep

#define RED 1
#define YELLOW 2
#define GREEN 3

#define TRAFFIC_LIGHT_STATE_MACHINE_STEP_TIME_SECONDS 1

// Define the states of the traffic light state machine
typedef enum {
  STATE_RED,
  STATE_YELLOW,
  STATE_GREEN,
} traffic_light_state_t;

// Define the events that can occur in the traffic light state machine
typedef enum {
  EVENT_NONE,
  EVENT_CAR_ARRIVES,
  EVENT_CAR_LEAVES,
  EVENT_TIMER_TICK,
} traffic_light_event_t;

// Define the actions that can be taken by the traffic light state machine
typedef enum {
  ACTION_NONE,
  ACTION_TURN_RED,
  ACTION_TURN_YELLOW,
  ACTION_TURN_GREEN,
} traffic_light_action_t;

// Define the data structure for the traffic light state machine
typedef struct {
  traffic_light_state_t state;
} traffic_light_t;

// Define the function that initializes the traffic light state machine
void traffic_light_init(traffic_light_t *traffic_light) {
  traffic_light->state = STATE_RED;
}

// Define the function that handles events in the traffic light state machine
traffic_light_action_t traffic_light_handle_event(traffic_light_t *traffic_light,
                                                   traffic_light_event_t event) {
  switch (traffic_light->state) {
    case STATE_RED:
      switch (event) {
        case EVENT_CAR_ARRIVES:
          return ACTION_TURN_YELLOW;
        case EVENT_TIMER_TICK:
          return ACTION_NONE;
        default:
          return ACTION_NONE;
      }
    case STATE_YELLOW:
      switch (event) {
        case EVENT_CAR_LEAVES:
          return ACTION_TURN_RED;
        case EVENT_TIMER_TICK:
          return ACTION_TURN_GREEN;
        default:
          return ACTION_NONE;
      }
    case STATE_GREEN:
      switch (event) {
        case EVENT_CAR_ARRIVES:
          return ACTION_TURN_YELLOW;
        case EVENT_TIMER_TICK:
          return ACTION_TURN_RED;
        default:
          return ACTION_NONE;
      }
    default:
      return ACTION_NONE;
  }
}

// Define the function that simulates the traffic light state machine
void traffic_light_simulate(traffic_light_t *traffic_light) {
  while (1) {
    // Handle random events
    int random_event = rand() % 3;
    traffic_light_event_t event;
    switch (random_event) {
      case 0:
        event = EVENT_CAR_ARRIVES;
        break;
      case 1:
        event = EVENT_CAR_LEAVES;
        break;
      default:
        event = EVENT_NONE;
        break;
    }

    // Handle the event
    traffic_light_action_t action = traffic_light_handle_event(traffic_light, event);

    // Take the action
    switch (action) {
      case ACTION_TURN_RED:
        traffic_light->state = STATE_RED;
        printf("Traffic light turned red\n");
        break;
      case ACTION_TURN_YELLOW:
        traffic_light->state = STATE_YELLOW;
        printf("Traffic light turned yellow\n");
        break;
      case ACTION_TURN_GREEN:
        traffic_light->state = STATE_GREEN;
        printf("Traffic light turned green\n");
        break;
      default:
        break;
    }

    // Sleep for a short period of time to simulate the passage of time
    sleep(TRAFFIC_LIGHT_STATE_MACHINE_STEP_TIME_SECONDS);
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the traffic light
  traffic_light_t traffic_light;
  traffic_light_init(&traffic_light);

  // Simulate the traffic light
  traffic_light_simulate(&traffic_light);

  return 0;
}