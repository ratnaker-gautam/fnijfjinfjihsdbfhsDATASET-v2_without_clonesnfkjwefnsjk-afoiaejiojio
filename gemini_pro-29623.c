//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a sentence
#define MAX_SENTENCE_LENGTH 1024

// Define the number of sentiment scores
#define NUM_SENTIMENT_SCORES 3

// Define the sentiment scores
#define SENTIMENT_SCORE_POSITIVE 1
#define SENTIMENT_SCORE_NEUTRAL 0
#define SENTIMENT_SCORE_NEGATIVE -1

// Create a function to get the sentiment score of a sentence
int get_sentiment_score(char *sentence) {
  // Check if the sentence is empty
  if (sentence == NULL || strlen(sentence) == 0) {
    return SENTIMENT_SCORE_NEUTRAL;
  }

  // Tokenize the sentence
  char *tokens[MAX_SENTENCE_LENGTH];
  int num_tokens = 0;
  char *token = strtok(sentence, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  // Count the number of positive and negative words in the sentence
  int num_positive_words = 0;
  int num_negative_words = 0;
  for (int i = 0; i < num_tokens; i++) {
    if (strcmp(tokens[i], "good") == 0 || strcmp(tokens[i], "great") == 0 || strcmp(tokens[i], "awesome") == 0) {
      num_positive_words++;
    } else if (strcmp(tokens[i], "bad") == 0 || strcmp(tokens[i], "terrible") == 0 || strcmp(tokens[i], "awful") == 0) {
      num_negative_words++;
    }
  }

  // Calculate the sentiment score
  int sentiment_score = 0;
  if (num_positive_words > num_negative_words) {
    sentiment_score = SENTIMENT_SCORE_POSITIVE;
  } else if (num_negative_words > num_positive_words) {
    sentiment_score = SENTIMENT_SCORE_NEGATIVE;
  } else {
    sentiment_score = SENTIMENT_SCORE_NEUTRAL;
  }

  return sentiment_score;
}

// Create a function to test the sentiment analysis tool
void test_sentiment_analysis_tool() {
  // Define some test sentences
  char *sentences[] = {
    "This is a great movie!",
    "This movie is terrible!",
    "This is an okay movie.",
    "I don't really like this movie."
  };

  // Get the sentiment score for each sentence
  for (int i = 0; i < sizeof(sentences) / sizeof(char *); i++) {
    int sentiment_score = get_sentiment_score(sentences[i]);

    // Print the sentence and the sentiment score
    printf("Sentence: %s\n", sentences[i]);
    printf("Sentiment score: %d\n\n", sentiment_score);
  }
}

// Create a main function
int main() {
  // Test the sentiment analysis tool
  test_sentiment_analysis_tool();

  return 0;
}