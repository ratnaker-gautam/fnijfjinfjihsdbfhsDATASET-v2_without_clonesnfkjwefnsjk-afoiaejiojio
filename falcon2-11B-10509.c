//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

int main() {
  // Linus Torvalds' favorite number
  int lt_num = 42;
  
  // Defining the sampling frequency
  double fs = 44100.0;
  
  // Defining the number of samples
  int N = (int)(fs * 5.0);
  
  // Defining the input signal
  double signal[N];
  
  // Initializing the input signal
  for (int i = 0; i < N; i++) {
    signal[i] = sin(i * 2 * M_PI * 440.0 / fs);
  }
  
  // Defining the frequency vector
  double freq[N];
  
  // Defining the amplitude vector
  double amp[N];
  
  // Defining the phase vector
  double phase[N];
  
  // Calculating the Fourier transform of the input signal
  for (int i = 0; i < N; i++) {
    freq[i] = i * 2 * M_PI / N;
    amp[i] = 0.0;
    phase[i] = 0.0;
  }
  
  // Calculating the Fourier transform of the input signal
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      freq[i] += signal[j] * cos(j * 2 * M_PI * i / N);
      amp[i] += signal[j] * sin(j * 2 * M_PI * i / N);
      phase[i] += atan2(sin(j * 2 * M_PI * i / N), cos(j * 2 * M_PI * i / N));
    }
  }
  
  // Calculating the inverse Fourier transform of the frequency spectrum
  for (int i = 0; i < N; i++) {
    signal[i] = amp[i] * cos(freq[i] * fs) + phase[i] * sin(freq[i] * fs);
  }
  
  // Printing the input signal
  printf("Input signal:\n");
  for (int i = 0; i < N; i++) {
    printf("%f\n", signal[i]);
  }
  
  // Printing the frequency spectrum
  printf("\nFrequency spectrum:\n");
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", freq[i], amp[i], phase[i]);
  }
  
  // Printing the output signal
  printf("\nOutput signal:\n");
  for (int i = 0; i < N; i++) {
    printf("%f\n", signal[i]);
  }
  
  return 0;
}