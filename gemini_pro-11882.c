//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
// Behold, the ethereal dance of temperature,
// A symphony of numbers, a cosmic resonance.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A celestial orb, our sensor,
// Whispering secrets of warmth and chill.
int sensor;

// An ancient ritual, a dance of shadows,
// Where chaos yields to order, darkness to dawn.
int tempArr[100];

// The tapestry of time, unfurling its scrolls,
// A testament to the passage of moments, cold and warm.
int timeCounter;

// The symphony begins, a harmonious blend,
// Of algorithms and artistry, an enchanted thread.
int main(int argc, char *argv[]) {
  // A random seed, a touch of uncertainty,
  // To spice up the dance, a dash of cosmic alchemy.
  srand(time(NULL));

  // A loop, an endless spiral,
  // Where time and temperature intertwine, a mesmerizing whirl.
  while (1) {
    // The oracle speaks, a whisper of temperature,
    // A number etched in the celestial sphere.
    sensor = rand() % 100; // A random temperature, a dance of fate,

    // The array, a tapestry of time's passage,
    // A record of moments, a cosmic montage.
    tempArr[timeCounter++] = sensor; // Store the temperature, a mark of the hour,

    // A celestial ballet, a graceful sway,
    // The average temperature, a measure of the day.
    float avgTemp = 0;
    for (int i = 0; i < timeCounter; i++) // Traverse the array, a celestial sphere,
      avgTemp += tempArr[i]; // Sum the temperatures, a dance of numbers clear.
    avgTemp /= timeCounter; // Divide by time, a cosmic revelation,

    // The screen, a window to the ethereal realm,
    // Where numbers dance, a tale of warmth and helm.
    printf(
        "Time: %d\tTemperature: %d\tAverage Temperature: %f\n",
        timeCounter,            // Time's relentless march, a cosmic stride,
        sensor,                  // The current temperature, a whisper of the tide,
        avgTemp); // The average temperature, a harmony of the sphere,
  }

  return 0;
}