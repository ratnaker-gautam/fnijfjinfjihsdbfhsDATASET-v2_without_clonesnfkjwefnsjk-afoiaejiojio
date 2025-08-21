//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the light states
#define OFF 0
#define ON 1

// Define the light commands
#define TOGGLE 0
#define TURN_ON 1
#define TURN_OFF 2

// Define the maximum number of lights
#define MAX_LIGHTS 100

// Define the light struct
typedef struct light {
  int state;
} light;

// Define the smart home struct
typedef struct smart_home {
  light lights[MAX_LIGHTS];
  int num_lights;
} smart_home;

// Initialize the smart home
void init_smart_home(smart_home *home) {
  for (int i = 0; i < home->num_lights; i++) {
    home->lights[i].state = OFF;
  }
}

// Toggle the light at the given index
void toggle_light(smart_home *home, int index) {
  if (index < 0 || index >= home->num_lights) {
    printf("Invalid light index\n");
    return;
  }

  home->lights[index].state = !home->lights[index].state;
}

// Turn on the light at the given index
void turn_on_light(smart_home *home, int index) {
  if (index < 0 || index >= home->num_lights) {
    printf("Invalid light index\n");
    return;
  }

  home->lights[index].state = ON;
}

// Turn off the light at the given index
void turn_off_light(smart_home *home, int index) {
  if (index < 0 || index >= home->num_lights) {
    printf("Invalid light index\n");
    return;
  }

  home->lights[index].state = OFF;
}

// Print the state of the smart home
void print_smart_home(smart_home *home) {
  for (int i = 0; i < home->num_lights; i++) {
    printf("Light %d: %s\n", i, home->lights[i].state == ON ? "ON" : "OFF");
  }
}

// Main function
int main() {
  // Create a smart home
  smart_home home;

  // Initialize the smart home
  home.num_lights = 10;
  init_smart_home(&home);

  // Print the initial state of the smart home
  printf("Initial state of the smart home:\n");
  print_smart_home(&home);

  // Toggle the light at index 0
  toggle_light(&home, 0);

  // Turn on the light at index 1
  turn_on_light(&home, 1);

  // Turn off the light at index 2
  turn_off_light(&home, 2);

  // Print the updated state of the smart home
  printf("\nUpdated state of the smart home:\n");
  print_smart_home(&home);

  return 0;
}