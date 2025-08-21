//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// Define the number of features to use
#define NUM_FEATURES 10

// Define the number of classes
#define NUM_CLASSES 2

// Define the feature names
const char *feature_names[] = {
    "length",
    "num_words",
    "num_unique_words",
    "avg_word_length",
    "num_numbers",
    "num_symbols",
    "num_capital_letters",
    "num_exclamation_marks",
    "num_question_marks",
    "num_hashtags"
};

// Define the class names
const char *class_names[] = {
    "ham",
    "spam"
};

// Define the training data
const char *training_data[][NUM_FEATURES + 1] = {
    {"50", "10", "5", "5", "0", "0", "0", "0", "0", "0", "ham"},
    {"100", "20", "10", "5", "1", "0", "0", "0", "0", "0", "ham"},
    {"150", "30", "15", "5", "1", "0", "0", "0", "0", "1", "ham"},
    {"200", "40", "20", "5", "1", "1", "0", "0", "0", "1", "ham"},
    {"250", "50", "25", "5", "1", "1", "0", "0", "0", "1", "ham"},
    {"300", "60", "30", "5", "1", "1", "1", "0", "0", "1", "ham"},
    {"350", "70", "35", "5", "1", "1", "1", "0", "1", "1", "ham"},
    {"400", "80", "40", "5", "1", "1", "1", "1", "1", "1", "ham"},
    {"450", "90", "45", "5", "1", "1", "1", "1", "1", "1", "ham"},
    {"500", "100", "50", "5", "1", "1", "1", "1", "1", "1", "ham"},
    {"50", "10", "5", "5", "0", "0", "0", "0", "0", "0", "spam"},
    {"100", "20", "10", "5", "1", "0", "0", "0", "0", "0", "spam"},
    {"150", "30", "15", "5", "1", "0", "0", "0", "0", "1", "spam"},
    {"200", "40", "20", "5", "1", "1", "0", "0", "0", "1", "spam"},
    {"250", "50", "25", "5", "1", "1", "0", "0", "0", "1", "spam"},
    {"300", "60", "30", "5", "1", "1", "1", "0", "0", "1", "spam"},
    {"350", "70", "35", "5", "1", "1", "1", "0", "1", "1", "spam"},
    {"400", "80", "40", "5", "1", "1", "1", "1", "1", "1", "spam"},
    {"450", "90", "45", "5", "1", "1", "1", "1", "1", "1", "spam"},
    {"500", "100", "50", "5", "1", "1", "1", "1", "1", "1", "spam"}
};

// Define the number of training examples
const int num_training_examples = sizeof(training_data) / sizeof(training_data[0]);

// Define the model parameters
double weights[NUM_FEATURES];
double bias;

// Train the model
void train_model() {
    // Initialize the model parameters
    for (int i = 0; i < NUM_FEATURES; i++) {
        weights[i] = 0.0;
    }
    bias = 0.0;

    // Iterate over the training data
    for (int i = 0; i < num_training_examples; i++) {
        // Compute the predicted class
        double predicted_class = 0.0;
        for (int j = 0; j < NUM_FEATURES; j++) {
            predicted_class += weights[j] * atof(training_data[i][j]);
        }
        predicted_class += bias;

        // Update the model parameters
        for (int j = 0; j < NUM_FEATURES; j++) {
            weights[j] += (atof(training_data[i][NUM_FEATURES]) - predicted_class) * atof(training_data[i][j]);
        }
        bias += (atof(training_data[i][NUM_FEATURES]) - predicted_class);
    }
}

// Classify a message
int classify_message(const char *message) {
    // Extract the features from the message
    double features[NUM_FEATURES];
    features[0] = strlen(message);
    features[1] = 0;
    features[2] = 0;
    features[3] = 0;
    features[4] = 0;
    features[5] = 0;
    features[6] = 0;
    features[7] = 0;
    features[8] = 0;
    features[9] = 0;
    char *word = strtok((char *)message, " ");
    while (word != NULL) {
        features[1]++;
        features[2]++;
        features[3] += strlen(word);
        word = strtok(NULL, " ");
    }
    features[3] /= features[1];
    for (int i = 0; i < strlen(message); i++) {
        if (isdigit(message[i])) {
            features[4]++;
        } else if (ispunct(message[i])) {
            features[5]++;
        } else if (isupper(message[i])) {
            features[6]++;
        } else if (message[i] == '!') {
            features[7]++;
        } else if (message[i] == '?') {
            features[8]++;
        } else if (message[i] == '#') {
            features[9]++;
        }
    }

    // Compute the predicted class
    double predicted_class = 0.0;
    for (int i = 0; i < NUM_FEATURES; i++) {
        predicted_class += weights[i] * features[i];
    }
    predicted_class += bias;

    // Return the predicted class
    return predicted_class > 0.0 ? 1 : 0;
}

// Test the model
void test_model() {
    // Iterate over the training data
    for (int i = 0; i < num_training_examples; i++) {
        // Classify the message
        int predicted_class = classify_message(training_data[i][0]);

        // Print the results
        printf("Message: %s\n", training_data[i][0]);
        printf("Predicted class: %s\n", class_names[predicted_class]);
        printf("True class: %s\n", training_data[i][NUM_FEATURES]);
        printf("\n");
    }
}

// Main function
int main() {
    // Train the model
    train_model();

    // Test the model
    test_model();

    return 0;
}