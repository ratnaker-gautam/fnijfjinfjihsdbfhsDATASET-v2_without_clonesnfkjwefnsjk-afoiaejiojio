//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <complex.h>

// Define the number of classes
#define NUM_CLASSES 10

// Define the size of the image
#define IMAGE_SIZE 28

// Define the number of training images
#define NUM_TRAINING_IMAGES 60000

// Define the number of testing images
#define NUM_TESTING_IMAGES 10000

// Define the learning rate
#define LEARNING_RATE 0.1

// Define the number of epochs
#define NUM_EPOCHS 10

// Load the training data
int load_training_data(float *training_data, int *training_labels) {
  // Open the training data file
  FILE *f = fopen("train.csv", "r");
  if (f == NULL) {
    printf("Error opening training data file.\n");
    return -1;
  }

  // Read the training data
  for (int i = 0; i < NUM_TRAINING_IMAGES; i++) {
    for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE; j++) {
      fscanf(f, "%f,", &training_data[i * IMAGE_SIZE * IMAGE_SIZE + j]);
    }
    fscanf(f, "%d\n", &training_labels[i]);
  }

  // Close the training data file
  fclose(f);

  return 0;
}

// Load the testing data
int load_testing_data(float *testing_data, int *testing_labels) {
  // Open the testing data file
  FILE *f = fopen("test.csv", "r");
  if (f == NULL) {
    printf("Error opening testing data file.\n");
    return -1;
  }

  // Read the testing data
  for (int i = 0; i < NUM_TESTING_IMAGES; i++) {
    for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE; j++) {
      fscanf(f, "%f,", &testing_data[i * IMAGE_SIZE * IMAGE_SIZE + j]);
    }
    fscanf(f, "%d\n", &testing_labels[i]);
  }

  // Close the testing data file
  fclose(f);

  return 0;
}

// Initialize the weights
void initialize_weights(float *weights) {
  // Initialize the weights to random values between -1 and 1
  for (int i = 0; i < IMAGE_SIZE * IMAGE_SIZE * NUM_CLASSES; i++) {
    weights[i] = (float)rand() / (float)RAND_MAX * 2 - 1;
  }
}

// Train the model
void train_model(float *training_data, int *training_labels, float *weights) {
  // Iterate over the epochs
  for (int epoch = 0; epoch < NUM_EPOCHS; epoch++) {
    // Iterate over the training data
    for (int i = 0; i < NUM_TRAINING_IMAGES; i++) {
      // Calculate the output of the model
      float output[NUM_CLASSES];
      for (int j = 0; j < NUM_CLASSES; j++) {
        output[j] = 0;
        for (int k = 0; k < IMAGE_SIZE * IMAGE_SIZE; k++) {
          output[j] += weights[j * IMAGE_SIZE * IMAGE_SIZE + k] * training_data[i * IMAGE_SIZE * IMAGE_SIZE + k];
        }
      }

      // Calculate the loss
      float loss = 0;
      for (int j = 0; j < NUM_CLASSES; j++) {
        loss += (output[j] - (j == training_labels[i] ? 1 : 0)) * (output[j] - (j == training_labels[i] ? 1 : 0));
      }

      // Update the weights
      for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE * NUM_CLASSES; j++) {
        weights[j] -= LEARNING_RATE * (output[j] - (j == training_labels[i] ? 1 : 0)) * training_data[i * IMAGE_SIZE * IMAGE_SIZE + j];
      }
    }
  }
}

// Test the model
int test_model(float *testing_data, int *testing_labels, float *weights) {
  // Initialize the number of correct predictions to 0
  int num_correct_predictions = 0;

  // Iterate over the testing data
  for (int i = 0; i < NUM_TESTING_IMAGES; i++) {
    // Calculate the output of the model
    float output[NUM_CLASSES];
    for (int j = 0; j < NUM_CLASSES; j++) {
      output[j] = 0;
      for (int k = 0; k < IMAGE_SIZE * IMAGE_SIZE; k++) {
        output[j] += weights[j * IMAGE_SIZE * IMAGE_SIZE + k] * testing_data[i * IMAGE_SIZE * IMAGE_SIZE + k];
      }
    }

    // Get the predicted class
    int predicted_class = -1;
    float max_output = -1;
    for (int j = 0; j < NUM_CLASSES; j++) {
      if (output[j] > max_output) {
        max_output = output[j];
        predicted_class = j;
      }
    }

    // Check if the prediction is correct
    if (predicted_class == testing_labels[i]) {
      num_correct_predictions++;
    }
  }

  // Return the number of correct predictions
  return num_correct_predictions;
}

// Main function
int main() {
  // Allocate memory for the training data
  float *training_data = (float *)malloc(NUM_TRAINING_IMAGES * IMAGE_SIZE * IMAGE_SIZE * sizeof(float));
  if (training_data == NULL) {
    printf("Error allocating memory for training data.\n");
    return -1;
  }

  // Allocate memory for the training labels
  int *training_labels = (int *)malloc(NUM_TRAINING_IMAGES * sizeof(int));
  if (training_labels == NULL) {
    printf("Error allocating memory for training labels.\n");
    return -1;
  }

  // Load the training data
  if (load_training_data(training_data, training_labels) != 0) {
    printf("Error loading training data.\n");
    return -1;
  }

  // Allocate memory for the testing data
  float *testing_data = (float *)malloc(NUM_TESTING_IMAGES * IMAGE_SIZE * IMAGE_SIZE * sizeof(float));
  if (testing_data == NULL) {
    printf("Error allocating memory for testing data.\n");
    return -1;
  }

  // Allocate memory for the testing labels
  int *testing_labels = (int *)malloc(NUM_TESTING_IMAGES * sizeof(int));
  if (testing_labels == NULL) {
    printf("Error allocating memory for testing labels.\n");
    return -1;
  }

  // Load the testing data
  if (load_testing_data(testing_data, testing_labels) != 0) {
    printf("Error loading testing data.\n");
    return -1;
  }

  // Allocate memory for the weights
  float *weights = (float *)malloc(IMAGE_SIZE * IMAGE_SIZE * NUM_CLASSES * sizeof(float));
  if (weights == NULL) {
    printf("Error allocating memory for weights.\n");
    return -1;
  }

  // Initialize the weights
  initialize_weights(weights);

  // Train the model
  train_model(training_data, training_labels, weights);

  // Test the model
  int num_correct_predictions = test_model(testing_data, testing_labels, weights);

  // Print the number of correct predictions
  printf("Number of correct predictions: %d\n", num_correct_predictions);

  // Free the allocated memory
  free(training_data);
  free(training_labels);
  free(testing_data);
  free(testing_labels);
  free(weights);

  return 0;
}