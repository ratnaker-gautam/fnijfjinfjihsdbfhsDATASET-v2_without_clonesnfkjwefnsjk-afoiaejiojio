//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of classes
#define NUM_CLASSES 10

// Define the size of the images
#define IMAGE_SIZE 28

// Define the number of training images
#define NUM_TRAINING_IMAGES 60000

// Define the number of testing images
#define NUM_TESTING_IMAGES 10000

// Define the learning rate
#define LEARNING_RATE 0.01

// Define the number of epochs
#define NUM_EPOCHS 10
typedef int boolean;
#define true 1
#define false 0

// Load the training data
float training_data[NUM_TRAINING_IMAGES][IMAGE_SIZE * IMAGE_SIZE];
int training_labels[NUM_TRAINING_IMAGES];
unsigned char temp_array[IMAGE_SIZE * IMAGE_SIZE * NUM_TRAINING_IMAGES];
int count=0;

int main() {
  // Open the training data file
  FILE *training_data_file = fopen("train-images.idx3-ubyte", "rb");
  FILE *training_labels_file = fopen("train-labels.idx1-ubyte", "rb");
  

  for (int i = 0; i < NUM_TRAINING_IMAGES; i++) {
    // Read the image data
    fread(&temp_array[count], sizeof(char), IMAGE_SIZE * IMAGE_SIZE, training_data_file);
    for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE; j++) {
      training_data[i][j] = (float) temp_array[count] / 255.0;
      count++;
    }
    // Read the label
    fread(&training_labels[i], sizeof(char), 1, training_labels_file);
  }
  count=0;
  
  // Load the testing data
  float testing_data[NUM_TESTING_IMAGES][IMAGE_SIZE * IMAGE_SIZE];
  int testing_labels[NUM_TESTING_IMAGES];
  memset(testing_data, 0, NUM_TESTING_IMAGES*IMAGE_SIZE*IMAGE_SIZE*sizeof(float));

  FILE *testing_data_file = fopen("t10k-images.idx3-ubyte", "rb");
  FILE *testing_labels_file = fopen("t10k-labels.idx1-ubyte", "rb");
  
  for (int i = 0; i < NUM_TESTING_IMAGES; i++) {
    // Read the image data
    fread(&temp_array[count], sizeof(char), IMAGE_SIZE * IMAGE_SIZE, testing_data_file);
    for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE; j++) {
      testing_data[i][j] = (float) temp_array[count] / 255.0;
      count++;
    }
    // Read the label
    fread(&testing_labels[i], sizeof(char), 1, testing_labels_file);
  }

  // Initialize the weights and biases
  float weights[NUM_CLASSES][IMAGE_SIZE * IMAGE_SIZE];
  float biases[NUM_CLASSES];
  for (int i = 0; i < NUM_CLASSES; i++) {
    for (int j = 0; j < IMAGE_SIZE * IMAGE_SIZE; j++) {
      weights[i][j] = (float) rand() / (float) RAND_MAX;
    }
    biases[i] = (float) rand() / (float) RAND_MAX;
  }

  // Train the network
  for (int epoch = 0; epoch < NUM_EPOCHS; epoch++) {
    for (int i = 0; i < NUM_TRAINING_IMAGES; i++) {
      // Forward pass
      float logits[NUM_CLASSES];
      for (int j = 0; j < NUM_CLASSES; j++) {
        logits[j] = 0;
        for (int k = 0; k < IMAGE_SIZE * IMAGE_SIZE; k++) {
          logits[j] += weights[j][k] * training_data[i][k];
        }
        logits[j] += biases[j];
      }
      
      // Softmax function
      float probabilities[NUM_CLASSES];
      float sum = 0;
      for (int j = 0; j < NUM_CLASSES; j++) {
        probabilities[j] = exp(logits[j]);
        sum += probabilities[j];
      }
      for (int j = 0; j < NUM_CLASSES; j++) {
        probabilities[j] /= sum;
      }
      
      // Calculate the loss
      float loss = 0;
      for (int j = 0; j < NUM_CLASSES; j++) {
        if (j == training_labels[i]) {
          loss -= log(probabilities[j]);
        } else {
          loss -= log(1 - probabilities[j]);
        }
      }
      
      // Backpropagation
      for (int j = 0; j < NUM_CLASSES; j++) {
        for (int k = 0; k < IMAGE_SIZE * IMAGE_SIZE; k++) {
          weights[j][k] -= LEARNING_RATE * (probabilities[j] - (j == training_labels[i])) * training_data[i][k];
        }
        biases[j] -= LEARNING_RATE * (probabilities[j] - (j == training_labels[i]));
      }
    }
  }

  // Evaluate the network
  int correct = 0;
  for (int i = 0; i < NUM_TESTING_IMAGES; i++) {
    // Forward pass
    float logits[NUM_CLASSES];
    for (int j = 0; j < NUM_CLASSES; j++) {
      logits[j] = 0;
      for (int k = 0; k < IMAGE_SIZE * IMAGE_SIZE; k++) {
        logits[j] += weights[j][k] * testing_data[i][k];
      }
      logits[j] += biases[j];
    }
    
    // Softmax function
    float probabilities[NUM_CLASSES];
    float sum = 0;
    for (int j = 0; j < NUM_CLASSES; j++) {
      probabilities[j] = exp(logits[j]);
      sum += probabilities[j];
    }
    for (int j = 0; j < NUM_CLASSES; j++) {
      probabilities[j] /= sum;
    }
    
    // Get the predicted label
    int predicted_label = 0;
    float max_probability = 0;
    for (int j = 0; j < NUM_CLASSES; j++) {
      if (probabilities[j] > max_probability) {
        max_probability = probabilities[j];
        predicted_label = j;
      }
    }
    
    // Check if the prediction is correct
    if (predicted_label == testing_labels[i]) {
      correct++;
    }
  }
  float accuracy = (float) correct / (float) NUM_TESTING_IMAGES;
  printf("Accuracy: %.2f%%\n", accuracy * 100);

  return 0;
}