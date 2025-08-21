//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <complex.h>

#define N 100000

double watermark[N];
double original[N];
double watermarked[N];

void generate_watermark() {
  for (int i = 0; i < N; i++) {
    watermark[i] = (double)rand() / RAND_MAX;
  }
}

void embed_watermark() {
  for (int i = 0; i < N; i++) {
    watermarked[i] = original[i] + 0.01 * watermark[i];
  }
}

double calculate_correlation() {
  double mean_original = 0.0;
  double mean_watermarked = 0.0;
  for (int i = 0; i < N; i++) {
    mean_original += original[i];
    mean_watermarked += watermarked[i];
  }
  mean_original /= N;
  mean_watermarked /= N;
  
  double numerator = 0.0;
  double denominator1 = 0.0;
  double denominator2 = 0.0;
  for (int i = 0; i < N; i++) {
    numerator += (original[i] - mean_original) * (watermarked[i] - mean_watermarked);
    denominator1 += (original[i] - mean_original) * (original[i] - mean_original);
    denominator2 += (watermarked[i] - mean_watermarked) * (watermarked[i] - mean_watermarked);
  }
  
  return numerator / sqrt(denominator1 * denominator2);
}

int main() {
  // Generate original signal
  for (int i = 0; i < N; i++) {
    original[i] = sin(2 * M_PI * i / N);
  }
  
  // Generate watermark
  generate_watermark();
  
  // Embed watermark
  embed_watermark();
  
  // Calculate correlation
  double correlation = calculate_correlation();
  printf("Correlation: %f\n", correlation);
  
  return 0;
}