//Code Llama-13B DATASET v1.0 Category: Digital signal processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define BUFFER_SIZE 1000
#define WINDOW_SIZE 100
#define OVERLAP 50

void windowing(float* input, float* output, int n, int window_size) {
  for (int i = 0; i < n; i++) {
    int start = i * window_size;
    int end = start + window_size;
    float sum = 0;
    for (int j = start; j < end; j++) {
      sum += input[j];
    }
    output[i] = sum / window_size;
  }
}

void fft(float* input, float* output, int n) {
  for (int i = 0; i < n; i++) {
    float real = 0;
    float imag = 0;
    for (int j = 0; j < n; j++) {
      real += input[j] * cos(2 * M_PI * i * j / n);
      imag += input[j] * sin(2 * M_PI * i * j / n);
    }
    output[i] = sqrt(real * real + imag * imag);
  }
}

void ifft(float* input, float* output, int n) {
  for (int i = 0; i < n; i++) {
    float real = 0;
    float imag = 0;
    for (int j = 0; j < n; j++) {
      real += input[j] * cos(2 * M_PI * i * j / n);
      imag += input[j] * sin(2 * M_PI * i * j / n);
    }
    output[i] = sqrt(real * real + imag * imag);
  }
}

int main() {
  float input[BUFFER_SIZE];
  float output[BUFFER_SIZE];
  int window_size = WINDOW_SIZE;
  int overlap = OVERLAP;
  int n = BUFFER_SIZE;

  // Generate a random signal
  for (int i = 0; i < n; i++) {
    input[i] = (float)rand() / RAND_MAX;
  }

  // Windowing
  windowing(input, output, n, window_size);

  // FFT
  fft(output, output, n);

  // IFFT
  ifft(output, output, n);

  // Overlap-add
  for (int i = 0; i < n; i++) {
    output[i] += input[i];
  }

  // Normalize
  for (int i = 0; i < n; i++) {
    output[i] /= n;
  }

  // Write to file
  FILE* fp = fopen("output.txt", "w");
  for (int i = 0; i < n; i++) {
    fprintf(fp, "%f\n", output[i]);
  }
  fclose(fp);

  return 0;
}