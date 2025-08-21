//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Romeo and Juliet
// Fair Verona, where we lay our scene,
// A tale of star-crossed lovers, grief, and teen.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define our star-crossed lovers
typedef struct {
  double amplitude;
  double frequency;
  double phase;
} Waveform;

// Romeo, oh Romeo! Wherefore art thou Romeo?
Waveform romeo = {
  .amplitude = 1.0,
  .frequency = 1000.0,
  .phase = 0.0
};

// Juliet, fair Juliet! Thy beauty is unmatched.
Waveform juliet = {
  .amplitude = 0.5,
  .frequency = 1500.0,
  .phase = 0.5
};

// Digital signal processing, our faithful Friar
int main() {
  // Create our digital canvas, a time domain of 1 second
  int numSamples = 1000;
  double samplingFrequency = 44100.0;
  double sampleInterval = 1.0 / samplingFrequency;

  // Initialize our arrays to store the waveforms
  double romeoSamples[numSamples];
  double julietSamples[numSamples];

  // Calculate and fill the samples for Romeo
  for (int i = 0; i < numSamples; i++) {
    double time = sampleInterval * i;
    romeoSamples[i] = romeo.amplitude * sin(2.0 * M_PI * romeo.frequency * time + romeo.phase);
  }

  // Calculate and fill the samples for Juliet
  for (int i = 0; i < numSamples; i++) {
    double time = sampleInterval * i;
    julietSamples[i] = juliet.amplitude * sin(2.0 * M_PI * juliet.frequency * time + juliet.phase);
  }

  // Combine our star-crossed waveforms into one tragic song
  double combinedSamples[numSamples];
  for (int i = 0; i < numSamples; i++) {
    combinedSamples[i] = romeoSamples[i] + julietSamples[i];
  }

  // Play our sorrowful melody
  printf("Now, stand up, stand, an if thou be not Romeo,\n");
  printf("Stab home thy dagger and prevent the truth.\n");
  for (int i = 0; i < numSamples; i++) {
    printf("%.2f\n", combinedSamples[i]);
  }

  return 0;
}