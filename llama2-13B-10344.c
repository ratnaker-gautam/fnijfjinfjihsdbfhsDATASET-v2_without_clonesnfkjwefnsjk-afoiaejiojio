//LLAMA2-13B DATASET v1.0 Category: Game ; Style: calm
// A Calming Rainy Night

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Colors
#define GREEN   "\033[32m"
#define BLUE    "\033[34m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define RESET   "\033[0m"

// Variables
int raindrop_count = 0;
int rain_intensity = 0;
float rain_duration = 0;

// Functions
void rain_sound(int intensity) {
  if (intensity == 0) {
    printf(YELLOW "Raindrops are falling gently...\n");
  } else if (intensity == 1) {
    printf(GREEN "Rain is coming down harder now...\n");
  } else if (intensity == 2) {
    printf(BLUE "Rain is pouring down heavily...\n");
  }
}

void rain_effect(float duration) {
  if (duration == 0) {
    printf(RED "Rain has stopped.\n");
  } else if (duration == 1) {
    printf(YELLOW "Rain is slowly fading away...\n");
  } else if (duration == 2) {
    printf(GREEN "Rain is coming to an end...\n");
  }
}

int main() {
  // Raindrop simulation
  for (int i = 0; i < 100; i++) {
    raindrop_count++;
    if (raindrop_count % 10 == 0) {
      rain_intensity++;
      if (rain_intensity == 3) {
        rain_intensity = 0;
      }
    }
  }

  // Rain sound simulation
  for (int i = 0; i < 10; i++) {
    rain_sound(raindrop_count % 3);
    sleep(1);
  }

  // Rain effect simulation
  for (int i = 0; i < 3; i++) {
    rain_effect(raindrop_count % 2);
    sleep(2);
  }

  // Final message
  printf(RESET "A calming rainy night has come to an end...\n");

  return 0;
}