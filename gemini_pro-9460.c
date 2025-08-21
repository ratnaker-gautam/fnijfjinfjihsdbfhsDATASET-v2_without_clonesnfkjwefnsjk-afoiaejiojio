//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to generate a sine wave
float gen_sine(float freq, float amp, float t) {
  return amp * sin(2 * M_PI * freq * t);
}

// Function to apply a moving average filter to a signal
float moving_average(float* data, int len, int order) {
  float sum = 0;
  for (int i = 0; i < order; i++) {
    sum += data[i];
  }
  for (int i = order; i < len; i++) {
    sum += data[i] - data[i - order];
  }
  return sum / order;
}

int main() {
  // Define the parameters of the sine wave
  float freq = 100;
  float amp = 1;

  // Define the length of the signal
  int len = 1000;

  // Create an array to store the sine wave
  float data[len];

  // Generate the sine wave
  for (int i = 0; i < len; i++) {
    data[i] = gen_sine(freq, amp, i / 100.0);
  }

  // Define the order of the moving average filter
  int order = 10;

  // Create an array to store the filtered data
  float filtered[len];

  // Apply the moving average filter to the signal
  for (int i = 0; i < len; i++) {
    filtered[i] = moving_average(data, len, order);
  }

  // Print the original and filtered data to a file
  FILE *fp = fopen("signal.txt", "w");
  for (int i = 0; i < len; i++) {
    fprintf(fp, "%f %f\n", data[i], filtered[i]);
  }
  fclose(fp);

  return 0;
}