//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: future-proof
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <inttypes.h>

// Define a struct to represent a sentiment analysis result
typedef struct {
  double positive;
  double negative;
  double neutral;
} SentimentAnalysisResult;

// Define a function to perform sentiment analysis on a string
SentimentAnalysisResult analyze_sentiment(const char *text) {
  // Create a result struct
  SentimentAnalysisResult result = {0.0, 0.0, 0.0};

  // Iterate over the string and update the result struct
  for (const char *p = text; *p != '\0'; ++p) {
    // Check if the character is a positive indicator
    if (*p == '!') {
      result.positive += 1.0;
    }
    // Check if the character is a negative indicator
    else if (*p == '?') {
      result.negative += 1.0;
    }
    // Otherwise, the character is neutral
    else {
      result.neutral += 1.0;
    }
  }

  // Normalize the result struct
  double total = result.positive + result.negative + result.neutral;
  result.positive /= total;
  result.negative /= total;
  result.neutral /= total;

  // Return the result struct
  return result;
}

// Define a function to print a sentiment analysis result
void print_result(const SentimentAnalysisResult *result) {
  printf("Positive: %f\n", result->positive);
  printf("Negative: %f\n", result->negative);
  printf("Neutral: %f\n", result->neutral);
}

// Define a function to test the sentiment analysis function
void test_sentiment_analysis() {
  // Create a test string
  const char *test_string = "This is a test string!";

  // Perform sentiment analysis on the test string
  SentimentAnalysisResult result = analyze_sentiment(test_string);

  // Print the result
  print_result(&result);
}

// Define the main function
int main() {
  // Test the sentiment analysis function
  test_sentiment_analysis();

  return 0;
}