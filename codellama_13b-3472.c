//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: relaxed
/*
 * A unique C Sentiment Analysis tool example program in a relaxed style
 * This program is designed to analyze the sentiment of a given text input
 * and provide a sentiment score based on the presence of positive and
 * negative words in the text.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1000

// Define the positive and negative words to be used in the sentiment analysis
const char* positive_words[] = {
  "good", "great", "awesome", "excellent", "happy", "exciting", "interesting",
  "amazing", "fantastic", "super", "perfect", "wonderful", "outstanding",
  "incredible", "exceptional", "sensational", "stellar", "remarkable",
  "phenomenal", "superb", "fantastic", "incredible", "sensational",
  "stellar", "remarkable", "phenomenal", "superb"
};
const char* negative_words[] = {
  "bad", "horrible", "terrible", "awful", "disgusting", "unpleasant",
  "unhappy", "boring", "uneventful", "cringe", "depressing", "sad",
  "depressing", "sad", "frustrating", "unhelpful", "useless", "pathetic",
  "worthless", "hopeless", "disappointing", "disastrous", "failure",
  "defeat", "rejected", "denied", "unacceptable", "unbearable", "unendurable"
};

// Function to count the number of positive and negative words in a given text
int count_positive_words(const char* text) {
  int count = 0;
  for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
    if (strstr(text, positive_words[i]) != NULL) {
      count++;
    }
  }
  return count;
}

int count_negative_words(const char* text) {
  int count = 0;
  for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
    if (strstr(text, negative_words[i]) != NULL) {
      count++;
    }
  }
  return count;
}

// Function to calculate the sentiment score based on the number of positive and negative words
float calculate_sentiment_score(int positive_count, int negative_count) {
  return (float)positive_count / (positive_count + negative_count);
}

int main() {
  char input_text[MAX_INPUT_LENGTH];
  int positive_count, negative_count;
  float sentiment_score;

  // Get the input text from the user
  printf("Enter the text to be analyzed: ");
  fgets(input_text, MAX_INPUT_LENGTH, stdin);

  // Remove the newline character from the end of the input text
  input_text[strcspn(input_text, "\n")] = '\0';

  // Count the number of positive and negative words in the input text
  positive_count = count_positive_words(input_text);
  negative_count = count_negative_words(input_text);

  // Calculate the sentiment score based on the number of positive and negative words
  sentiment_score = calculate_sentiment_score(positive_count, negative_count);

  // Print the sentiment score
  printf("Sentiment score: %.2f\n", sentiment_score);

  return 0;
}