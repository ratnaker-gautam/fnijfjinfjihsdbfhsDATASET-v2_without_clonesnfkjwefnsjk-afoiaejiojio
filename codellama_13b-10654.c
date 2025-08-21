//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>

// Define the states of the traffic light
typedef enum { RED, GREEN, YELLOW } state_t;

// Define the traffic light controller
typedef struct {
  state_t state;
  int count;
} tlc_t;

// Initialize the traffic light controller
void tlc_init(tlc_t *tlc) {
  tlc->state = RED;
  tlc->count = 0;
}

// Update the traffic light controller
void tlc_update(tlc_t *tlc) {
  switch (tlc->state) {
    case RED:
      tlc->count++;
      if (tlc->count >= 10) {
        tlc->state = GREEN;
        tlc->count = 0;
      }
      break;
    case GREEN:
      tlc->count++;
      if (tlc->count >= 20) {
        tlc->state = YELLOW;
        tlc->count = 0;
      }
      break;
    case YELLOW:
      tlc->count++;
      if (tlc->count >= 5) {
        tlc->state = RED;
        tlc->count = 0;
      }
      break;
  }
}

// Print the traffic light state
void tlc_print(tlc_t *tlc) {
  switch (tlc->state) {
    case RED:
      printf("Red\n");
      break;
    case GREEN:
      printf("Green\n");
      break;
    case YELLOW:
      printf("Yellow\n");
      break;
  }
}

int main() {
  // Create a traffic light controller
  tlc_t tlc;
  tlc_init(&tlc);

  // Update the traffic light controller 100 times
  for (int i = 0; i < 100; i++) {
    tlc_update(&tlc);
  }

  // Print the traffic light state
  tlc_print(&tlc);

  return 0;
}