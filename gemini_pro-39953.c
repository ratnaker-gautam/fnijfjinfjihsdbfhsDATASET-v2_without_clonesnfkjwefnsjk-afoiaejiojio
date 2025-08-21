//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// Define the number of features to consider
#define NUM_FEATURES 5

// Define the features to consider
char *features[NUM_FEATURES] = {"!", "?", "URGENT", "FREE", "$$$"};

// Define the weights for each feature
int weights[NUM_FEATURES] = {1, 1, 3, 5, 10};

// Function to calculate the spam score of a message
int calculate_spam_score(char *message) {
  int score = 0;

  // Loop through each feature
  for (int i = 0; i < NUM_FEATURES; i++) {
    // Check if the feature is present in the message
    if (strstr(message, features[i]) != NULL) {
      // Add the weight of the feature to the score
      score += weights[i];
    }
  }

  return score;
}

// Function to classify a message as spam or not spam
int classify_message(char *message) {
  // Calculate the spam score of the message
  int score = calculate_spam_score(message);

  // Return 1 if the score is greater than or equal to 5, otherwise return 0
  return score >= 5;
}

int main() {
  // Get the message from the user
  char message[MAX_MESSAGE_SIZE];
  printf("Enter the message: ");
  fgets(message, MAX_MESSAGE_SIZE, stdin);

  // Classify the message as spam or not spam
  int is_spam = classify_message(message);

  // Print the result
  if (is_spam) {
    printf("The message is spam.\n");
  } else {
    printf("The message is not spam.\n");
  }

  return 0;
}