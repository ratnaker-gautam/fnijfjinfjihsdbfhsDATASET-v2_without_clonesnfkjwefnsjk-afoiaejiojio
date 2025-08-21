//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: modular
// File: light_control.c
  // Author: User
  // Description: Example program for a modular smart home light control system

  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  // Define constants
  #define LIGHT_COUNT 3
  #define LIGHT_NAME_LEN 10

  // Define data structures
  typedef struct {
    char name[LIGHT_NAME_LEN];
    int on;
  } light_t;

  typedef struct {
    light_t lights[LIGHT_COUNT];
  } light_control_t;

  // Define functions
  void print_light_status(light_control_t* light_control) {
    for (int i = 0; i < LIGHT_COUNT; i++) {
      printf("Light %d: %s\n", i, light_control->lights[i].on ? "on" : "off");
    }
  }

  void turn_light_on(light_control_t* light_control, int index) {
    if (index < LIGHT_COUNT) {
      light_control->lights[index].on = 1;
    }
  }

  void turn_light_off(light_control_t* light_control, int index) {
    if (index < LIGHT_COUNT) {
      light_control->lights[index].on = 0;
    }
  }

  // Main function
  int main() {
    light_control_t light_control = {
      {
        { "Kitchen", 0 },
        { "Living Room", 0 },
        { "Bedroom", 0 }
      }
    };

    print_light_status(&light_control);

    turn_light_on(&light_control, 0);
    turn_light_off(&light_control, 1);

    print_light_status(&light_control);

    return 0;
  }