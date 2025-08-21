//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
// The Adventure of the Dancing Lights, a Traffic Light Controller by Sherlock Holmes

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic light states
enum TrafficLightState {
  RED,
  YELLOW,
  GREEN,
  BLINKING_YELLOW,
  OFF
};

// Traffic light colors
char *TrafficLightColors[] = {
  "Red",
  "Yellow",
  "Green",
  "Blinking Yellow",
  "Off"
};

// Initialize traffic lights
int numLights = 4;
enum TrafficLightState lights[4] = { RED, RED, RED, RED };
int lightDurations[4] = { 30, 5, 30, 5 };
int currentLight = 0;
int currentTime = 0;

// Watson, our assistant
void WatsonAssist() {
  printf("Watson: Master Holmes, the lights are misbehaving!\n");
}

// Holmes, the mastermind
void HolmesInvestigate() {
  printf("Holmes: Elementary, my dear Watson. I shall deduce the pattern forthwith.\n");
}

// Set traffic light state
void SetLightState(int light, enum TrafficLightState state) {
  lights[light] = state;
  printf("Holmes: Light %d set to %s.\n", light + 1, TrafficLightColors[state]);
}

// Advance time and change light states
void AdvanceTime() {
  currentTime++;
  
  // Check if current light has timed out
  if (currentTime % lightDurations[currentLight] == 0) {
    // Advance to next light
    currentLight = (currentLight + 1) % numLights;
    
    // Set new light state
    switch (currentLight) {
      case 0:
        SetLightState(currentLight, GREEN);
        break;
      case 1:
        SetLightState(currentLight, YELLOW);
        break;
      case 2:
        SetLightState(currentLight, RED);
        break;
      case 3:
        SetLightState(currentLight, BLINKING_YELLOW);
        break;
    }
  }
}

// Main function
int main() {
  // Welcome message
  printf("Holmes: Good evening, Watson. I have devised a traffic light controller.\n");
  
  // Seed random number generator
  srand(time(NULL));
  
  // Initialize traffic lights
  for (int i = 0; i < numLights; i++) {
    SetLightState(i, (enum TrafficLightState)rand() % 4);
  }
  
  // Simulation loop
  while (1) {
    // Advance time
    AdvanceTime();

    // Display traffic light states
    printf("\nCurrent traffic light states:\n");
    for (int i = 0; i < numLights; i++) {
      printf("Light %d: %s\n", i + 1, TrafficLightColors[lights[i]]);
    }
    
    // Check for assistance
    if (rand() % 10 == 0) {
      WatsonAssist();
      HolmesInvestigate();
    }
  }
  
  return 0;
}