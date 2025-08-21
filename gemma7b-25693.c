//Gemma-7B DATASET v1.0 Category: Image Classification system ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1024

int main() {
  int img_data[MAX] = {
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 0, 0, 0
  };

  int img_label = classify_image(img_data);

  printf("Image label: %d\n", img_label);

  return 0;
}

int classify_image(int *img_data) {
  int features[MAX] = {
    sum_square(img_data),
    average_brightness(img_data),
    contrast(img_data)
  };

  int label = find_label(features);

  return label;
}

int sum_square(int *img_data) {
  int sum = 0;

  for (int i = 0; i < MAX; i++) {
    sum += img_data[i] * img_data[i] * img_data[i];
  }

  return sum;
}

int average_brightness(int *img_data) {
  int avg_brightness = 0;

  for (int i = 0; i < MAX; i++) {
    avg_brightness += img_data[i];
  }

  return avg_brightness / MAX;
}

int contrast(int *img_data) {
  int contrast = 0;

  for (int i = 0; i < MAX; i++) {
    contrast += abs(img_data[i] - average_brightness(img_data));
  }

  return contrast;
}

int find_label(int *features) {
  int label = 0;

  if (features[0] > 1000) {
    label = 1;
  } else if (features[1] < 50) {
    label = 2;
  } else if (features[2] > 20) {
    label = 3;
  }

  return label;
}