//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define the image size
#define IMAGE_WIDTH 28
#define IMAGE_HEIGHT 28

// Define the number of classes
#define NUM_CLASSES 10

// Define the number of training examples
#define NUM_TRAIN_EXAMPLES 60000

// Define the number of test examples
#define NUM_TEST_EXAMPLES 10000

// Define the learning rate
#define LEARNING_RATE 0.001

// Define the number of epochs
#define NUM_EPOCHS 10

// Create a structure to represent an image
typedef struct {
  float data[IMAGE_WIDTH * IMAGE_HEIGHT];
  int label;
} Image;

// Create a structure to represent a neural network
typedef struct {
  float weights[IMAGE_WIDTH * IMAGE_HEIGHT][NUM_CLASSES];
  float biases[NUM_CLASSES];
} NeuralNetwork;

// Initialize the neural network
void init_network(NeuralNetwork *network) {
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    for (int j = 0; j < NUM_CLASSES; j++) {
      network->weights[i][j] = (float)rand() / (float)RAND_MAX;
    }
  }

  for (int i = 0; i < NUM_CLASSES; i++) {
    network->biases[i] = 0.0f;
  }
}

// Forward pass through the neural network
void forward_pass(NeuralNetwork *network, Image *image, float *output) {
  for (int i = 0; i < NUM_CLASSES; i++) {
    output[i] = 0.0f;
    for (int j = 0; j < IMAGE_WIDTH * IMAGE_HEIGHT; j++) {
      output[i] += image->data[j] * network->weights[j][i];
    }
    output[i] += network->biases[i];
  }
}

// Calculate the softmax function
void softmax(float *output) {
  float sum = 0.0f;
  for (int i = 0; i < NUM_CLASSES; i++) {
    sum += exp(output[i]);
  }

  for (int i = 0; i < NUM_CLASSES; i++) {
    output[i] = exp(output[i]) / sum;
  }
}

// Calculate the cross-entropy loss
float cross_entropy_loss(Image *image, float *output) {
  float loss = 0.0f;
  for (int i = 0; i < NUM_CLASSES; i++) {
    if (i == image->label) {
      loss += -log(output[i]);
    }
  }

  return loss;
}

// Update the neural network weights and biases
void update_network(NeuralNetwork *network, Image *image, float *output) {
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    for (int j = 0; j < NUM_CLASSES; j++) {
      network->weights[i][j] -= LEARNING_RATE * (output[j] - (i == image->label ? 1.0f : 0.0f)) * image->data[i];
    }
  }

  for (int i = 0; i < NUM_CLASSES; i++) {
    network->biases[i] -= LEARNING_RATE * (output[i] - (i == image->label ? 1.0f : 0.0f));
  }
}

// Train the neural network
void train_network(NeuralNetwork *network, Image *train_images, int *train_labels) {
  for (int epoch = 0; epoch < NUM_EPOCHS; epoch++) {
    for (int i = 0; i < NUM_TRAIN_EXAMPLES; i++) {
      float output[NUM_CLASSES];
      forward_pass(network, &train_images[i], output);
      softmax(output);
      float loss = cross_entropy_loss(&train_images[i], output);

      update_network(network, &train_images[i], output);

      if (i % 1000 == 0) {
        printf("Epoch %d, Example %d, Loss: %f\n", epoch, i, loss);
      }
    }
  }
}

// Test the neural network
void test_network(NeuralNetwork *network, Image *test_images, int *test_labels) {
  int correct = 0;
  for (int i = 0; i < NUM_TEST_EXAMPLES; i++) {
    float output[NUM_CLASSES];
    forward_pass(network, &test_images[i], output);
    softmax(output);

    int predicted_label = -1;
    float max_prob = 0.0f;
    for (int j = 0; j < NUM_CLASSES; j++) {
      if (output[j] > max_prob) {
        max_prob = output[j];
        predicted_label = j;
      }
    }

    if (predicted_label == test_labels[i]) {
      correct++;
    }
  }

  printf("Accuracy: %f\n", (float)correct / (float)NUM_TEST_EXAMPLES);
}

// Load the MNIST dataset
void load_mnist_dataset(Image *images, int *labels) {
  // Load the training data
  FILE *train_images_file = fopen("train-images.idx3-ubyte", "rb");
  FILE *train_labels_file = fopen("train-labels.idx1-ubyte", "rb");

  fread(images, sizeof(Image), NUM_TRAIN_EXAMPLES, train_images_file);
  fread(labels, sizeof(int), NUM_TRAIN_EXAMPLES, train_labels_file);

  fclose(train_images_file);
  fclose(train_labels_file);

  // Load the test data
  FILE *test_images_file = fopen("test-images.idx3-ubyte", "rb");
  FILE *test_labels_file = fopen("test-labels.idx1-ubyte", "rb");

  fread(images + NUM_TRAIN_EXAMPLES, sizeof(Image), NUM_TEST_EXAMPLES, test_images_file);
  fread(labels + NUM_TRAIN_EXAMPLES, sizeof(int), NUM_TEST_EXAMPLES, test_labels_file);

  fclose(test_images_file);
  fclose(test_labels_file);

  // Normalize the data
  for (int i = 0; i < NUM_TRAIN_EXAMPLES + NUM_TEST_EXAMPLES; i++) {
    for (int j = 0; j < IMAGE_WIDTH * IMAGE_HEIGHT; j++) {
      images[i].data[j] /= 255.0f;
    }
  }
}

int main() {
  // Load the MNIST dataset
  Image images[NUM_TRAIN_EXAMPLES + NUM_TEST_EXAMPLES];
  int labels[NUM_TRAIN_EXAMPLES + NUM_TEST_EXAMPLES];
  load_mnist_dataset(images, labels);

  // Initialize the neural network
  NeuralNetwork network;
  init_network(&network);

  // Train the neural network
  train_network(&network, images, labels);

  // Test the neural network
  test_network(&network, images + NUM_TRAIN_EXAMPLES, labels + NUM_TRAIN_EXAMPLES);

  return 0;
}