//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the light states
#define OFF 0
#define ON 1

// Define the light commands
#define SWITCH_ON 1
#define SWITCH_OFF 0

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Declare the light states
int lights[MAX_LIGHTS];

// Declare the light commands
int commands[MAX_LIGHTS];

// Function to initialize the light states
void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i] = OFF;
  }
}

// Function to initialize the light commands
void init_commands() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    commands[i] = SWITCH_OFF;
  }
}

// Function to process the light commands
void process_commands() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (commands[i] == SWITCH_ON) {
      lights[i] = ON;
    } else if (commands[i] == SWITCH_OFF) {
      lights[i] = OFF;
    }
  }
}

// Function to print the light states
void print_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    printf("Light %d: %s\n", i + 1, lights[i] == ON ? "ON" : "OFF");
  }
}

int main() {
  // Initialize the light states
  init_lights();

  // Initialize the light commands
  init_commands();

  // Process the light commands
  process_commands();

  // Print the light states
  print_lights();

  return 0;
}