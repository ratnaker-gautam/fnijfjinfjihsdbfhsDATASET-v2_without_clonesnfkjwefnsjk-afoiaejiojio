//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_CLASSES 10
#define NUM_FEATURES 784

typedef struct {
  float features[NUM_FEATURES];
  int label;
} Image;

float sigmoid(float x) {
  return 1 / (1 + exp(-x));
}

float dot_product(float *a, float *b, int n) {
  float result = 0;
  for (int i = 0; i < n; i++) {
    result += a[i] * b[i];
  }
  return result;
}

void train(Image *images, int num_images, float *weights) {
  for (int i = 0; i < num_images; i++) {
    float *features = images[i].features;
    int label = images[i].label;

    float logits[NUM_CLASSES];
    for (int j = 0; j < NUM_CLASSES; j++) {
      logits[j] = dot_product(features, weights + j * NUM_FEATURES, NUM_FEATURES);
    }

    float probs[NUM_CLASSES];
    for (int j = 0; j < NUM_CLASSES; j++) {
      probs[j] = sigmoid(logits[j]);
    }

    float loss = -log(probs[label]);

    for (int j = 0; j < NUM_CLASSES; j++) {
      weights[j * NUM_FEATURES + label] -= loss * probs[j];
      for (int k = 0; k < NUM_FEATURES; k++) {
        weights[j * NUM_FEATURES + k] -= loss * probs[j] * features[k];
      }
    }
  }
}

int predict(float *features, float *weights) {
  float logits[NUM_CLASSES];
  for (int i = 0; i < NUM_CLASSES; i++) {
    logits[i] = dot_product(features, weights + i * NUM_FEATURES, NUM_FEATURES);
  }

  float probs[NUM_CLASSES];
  for (int i = 0; i < NUM_CLASSES; i++) {
    probs[i] = sigmoid(logits[i]);
  }

  int label = 0;
  float max_prob = 0;
  for (int i = 1; i < NUM_CLASSES; i++) {
    if (probs[i] > max_prob) {
      max_prob = probs[i];
      label = i;
    }
  }

  return label;
}

int main() {
  // Load the training data.
  Image images[60000];
  FILE *file = fopen("train-images-idx3-ubyte", "rb");
  fread(images, sizeof(Image), 60000, file);
  fclose(file);

  // Load the training labels.
  int labels[60000];
  file = fopen("train-labels-idx1-ubyte", "rb");
  fread(labels, sizeof(int), 60000, file);
  fclose(file);

  // Initialize the weights.
  float weights[NUM_CLASSES * NUM_FEATURES];
  for (int i = 0; i < NUM_CLASSES * NUM_FEATURES; i++) {
    weights[i] = 0;
  }

  // Train the model.
  train(images, 60000, weights);

  // Load the test data.
  Image test_images[10000];
  file = fopen("test-images-idx3-ubyte", "rb");
  fread(test_images, sizeof(Image), 10000, file);
  fclose(file);

  // Load the test labels.
  int test_labels[10000];
  file = fopen("test-labels-idx1-ubyte", "rb");
  fread(test_labels, sizeof(int), 10000, file);
  fclose(file);

  // Evaluate the model.
  int correct = 0;
  for (int i = 0; i < 10000; i++) {
    int prediction = predict(test_images[i].features, weights);
    if (prediction == test_labels[i]) {
      correct++;
    }
  }

  float accuracy = (float)correct / 10000;
  printf("Accuracy: %f\n", accuracy);

  return 0;
}