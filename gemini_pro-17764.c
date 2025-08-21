//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define IMAGE_SIZE 28

typedef struct {
  float data[IMAGE_SIZE * IMAGE_SIZE];
  int label;
} Image;

typedef struct {
  float weights[IMAGE_SIZE * IMAGE_SIZE];
  float biases[IMAGE_SIZE * IMAGE_SIZE];
} Model;

Image read_image(char *filename) {
  Image image;
  FILE *fp = fopen(filename, "rb");
  fread(image.data, sizeof(float), IMAGE_SIZE * IMAGE_SIZE, fp);
  image.label = fgetc(fp);
  fclose(fp);
  return image;
}

Model create_model() {
  Model model;
  for (int i = 0; i < IMAGE_SIZE * IMAGE_SIZE; i++) {
    model.weights[i] = (float)rand() / RAND_MAX;
    model.biases[i] = (float)rand() / RAND_MAX;
  }
  return model;
}

float sigmoid(float x) {
  return 1 / (1 + exp(-x));
}

float dot_product(float *a, float *b, int size) {
  float sum = 0;
  for (int i = 0; i < size; i++) {
    sum += a[i] * b[i];
  }
  return sum;
}

Image classify_image(Image image, Model model) {
  float logits[IMAGE_SIZE * IMAGE_SIZE];
  for (int i = 0; i < IMAGE_SIZE * IMAGE_SIZE; i++) {
    logits[i] = dot_product(image.data, model.weights + i, IMAGE_SIZE * IMAGE_SIZE) + model.biases[i];
  }
  for (int i = 0; i < IMAGE_SIZE * IMAGE_SIZE; i++) {
    logits[i] = sigmoid(logits[i]);
  }
  int max_index = 0;
  float max_value = logits[0];
  for (int i = 1; i < IMAGE_SIZE * IMAGE_SIZE; i++) {
    if (logits[i] > max_value) {
      max_index = i;
      max_value = logits[i];
    }
  }
  image.label = max_index;
  return image;
}

int main() {
  srand(time(NULL));
  Image image = read_image("image.bin");
  Model model = create_model();
  Image classified_image = classify_image(image, model);
  printf("Label: %d\n", classified_image.label);
  return 0;
}