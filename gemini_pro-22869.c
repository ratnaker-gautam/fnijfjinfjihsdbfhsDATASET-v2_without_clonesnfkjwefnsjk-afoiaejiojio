//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define IMAGE_WIDTH 28
#define IMAGE_HEIGHT 28

typedef struct {
  unsigned char data[IMAGE_WIDTH * IMAGE_HEIGHT];
} Image;

typedef struct {
  float probabilities[10];
} Classification;

Image load_image(const char *filename) {
  Image image;
  FILE *file = fopen(filename, "rb");
  fread(image.data, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, file);
  fclose(file);
  return image;
}

Classification classify_image(Image image) {
  Classification classification;
  // Pretend to do some image classification here.
  for (int i = 0; i < 10; i++) {
    classification.probabilities[i] = (float)rand() / RAND_MAX;
  }
  return classification;
}

void print_classification(Classification classification) {
  for (int i = 0; i < 10; i++) {
    printf("Probability of class %d: %.2f\n", i, classification.probabilities[i]);
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <image_filename>\n", argv[0]);
    return 1;
  }

  Image image = load_image(argv[1]);
  Classification classification = classify_image(image);
  print_classification(classification);

  return 0;
}