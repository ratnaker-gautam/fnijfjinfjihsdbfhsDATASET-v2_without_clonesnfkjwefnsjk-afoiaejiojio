//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
// Welcome to the City of Tomorrow, where our traffic lights are powered by advanced AI!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

// Initialize our futuristic traffic light system
typedef enum { RED, GREEN, AMBER } LightState;
LightState northSouthLight = RED;
LightState eastWestLight = RED;
bool pedestrianButton = false;

// Function to simulate the passage of time
void timeStep() {
  // Update traffic light states according to state transition rules
  switch (northSouthLight) {
    case RED:
      if (eastWestLight == GREEN) {
        northSouthLight = AMBER;
      }
      break;
    case AMBER:
      northSouthLight = GREEN;
      eastWestLight = RED;
      break;
    case GREEN:
      if (pedestrianButton) {
        northSouthLight = AMBER;
        eastWestLight = RED;
      }
      break;
  }

  // Update pedestrian button status
  if (rand() % 5 == 0) {
    pedestrianButton = true;
  } else {
    pedestrianButton = false;
  }
}

// Function to display the current state of the traffic lights
void displayLights() {
  // Use futuristic colors and symbols to represent light states
  printf("\n    ░░▄▄▄░░▄▄▄    ░░▄▄▄░░▄▄▄  \n");
  printf("    ░░█▄█░░█▄█    ░░█▄█░░█▄█  \n");
  printf("   ░░█████████░░░░█████████░░ \n");
  printf("   ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒ \n");
  printf("   ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒ \n");
  printf("    ▒▒▒▒█░░░▒▒▒▒▒▒▒▒█░░░▒▒▒▒▒    \n");
  printf("     ▒▒▒░░▒▒▒▒▒▒▒▒▒▒▒▒▒▒░░▒▒▒     \n");
  printf("     ▒▒▒░░▒▒▒▒▒▒▒▒▒▒▒▒▒▒░░▒▒▒     \n");
  printf("     ▒▒▒░░████████████░░▒▒▒     \n");
  printf("     ▒▒▒░░█░░░▒▒▒▒▒▒█░░░▒▒▒     \n");
  printf("   ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒ \n");
  printf("   ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒ \n");
  printf("   ░░█████████░░░░█████████░░ \n");
  printf("    ░░█▄█░░█▄█    ░░█▄█░░█▄█  \n");
  printf("    ░░▄▄▄░░▄▄▄    ░░▄▄▄░░▄▄▄  \n");

  // Display current light states
  switch (northSouthLight) {
    case RED:
      printf("\n  North-South: ░░▓▓▓  ");
      break;
    case AMBER:
      printf("\n  North-South: ░░░▒▒▒  ");
      break;
    case GREEN:
      printf("\n  North-South: ░░░░░░  ");
      break;
  }

  switch (eastWestLight) {
    case RED:
      printf("  East-West:  ░░▓▓▓░░\n\n");
      break;
    case AMBER:
      printf("  East-West:  ░░░▒▒▒░░\n\n");
      break;
    case GREEN:
      printf("  East-West:  ░░░░░░░░\n\n");
      break;
  }
}

// Main function to run our futuristic traffic light system
int main() {
  // Initialize random seed for pedestrian button simulation
  srand(time(NULL));

  // Welcome to the City of Tomorrow
  printf("Welcome to the City of Tomorrow! Our traffic lights are powered by advanced AI.\n\n");

  // Run the traffic light simulation indefinitely
  while (1) {
    displayLights();
    timeStep();
    sleep(1);
  }

  return 0;
}