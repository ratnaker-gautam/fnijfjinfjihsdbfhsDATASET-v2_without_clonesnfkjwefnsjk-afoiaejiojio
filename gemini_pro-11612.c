//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a sentence
#define MAX_SENTENCE_LENGTH 1000

// Define the number of sentiment scores
#define NUM_SENTIMENT_SCORES 5

// Define the sentiment scores
const char *sentiment_scores[] = {"Very negative", "Negative", "Neutral", "Positive", "Very positive"};

// Define the function to get the sentiment score of a sentence
int get_sentiment_score(char *sentence) {
  // Initialize the sentiment score to 0
  int sentiment_score = 0;

  // Loop through the words in the sentence
  for (char *word = strtok(sentence, " "); word != NULL; word = strtok(NULL, " ")) {
    // Get the sentiment score of the word
    int word_sentiment_score = get_word_sentiment_score(word);

    // Add the word sentiment score to the sentence sentiment score
    sentiment_score += word_sentiment_score;
  }

  // Return the sentence sentiment score
  return sentiment_score;
}

// Define the function to get the sentiment score of a word
int get_word_sentiment_score(char *word) {
  // Initialize the word sentiment score to 0
  int word_sentiment_score = 0;

  // Check if the word is positive
  if (strstr(word, "good") != NULL || strstr(word, "great") != NULL || strstr(word, "awesome") != NULL) {
    word_sentiment_score = 1;
  }
  // Check if the word is negative
  else if (strstr(word, "bad") != NULL || strstr(word, "terrible") != NULL || strstr(word, "awful") != NULL) {
    word_sentiment_score = -1;
  }

  // Return the word sentiment score
  return word_sentiment_score;
}

// Define the main function
int main() {
  // Get the sentence from the user
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Get the sentiment score of the sentence
  int sentiment_score = get_sentiment_score(sentence);

  // Print the sentiment score of the sentence
  printf("The sentiment score of the sentence is: %s\n", sentiment_scores[sentiment_score + 2]);

  return 0;
}