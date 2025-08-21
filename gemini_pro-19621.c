//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100

// Define the sentiment scores for each word
int sentiment_scores[MAX_WORDS];

// Initialize the sentiment scores
void init_sentiment_scores() {
  for (int i = 0; i < MAX_WORDS; i++) {
    sentiment_scores[i] = 0;
  }

  // Add some example words and their sentiment scores
  sentiment_scores[0] = 1; // "good"
  sentiment_scores[1] = -1; // "bad"
}

// Tokenize a sentence into words
char** tokenize_sentence(char* sentence) {
  // Allocate memory for the words
  char** words = malloc(MAX_WORDS * sizeof(char*));

  // Tokenize the sentence
  char* token = strtok(sentence, " ");
  int i = 0;
  while (token != NULL) {
    words[i] = token;
    i++;
    token = strtok(NULL, " ");
  }

  // Return the words
  return words;
}

// Calculate the sentiment score for a sentence
int calculate_sentiment_score(char** words) {
  // Initialize the sentiment score
  int sentiment_score = 0;

  // Iterate over the words
  for (int i = 0; i < MAX_WORDS; i++) {
    // Get the sentiment score for the word
    int word_sentiment_score = sentiment_scores[i];

    // Add the word's sentiment score to the sentence's sentiment score
    sentiment_score += word_sentiment_score;
  }

  // Return the sentence's sentiment score
  return sentiment_score;
}

// Analyze the sentiment of a text
void analyze_sentiment(char* text) {
  // Tokenize the text into sentences
  char** sentences = malloc(MAX_SENTENCES * sizeof(char*));
  char* sentence = strtok(text, ".");
  int i = 0;
  while (sentence != NULL) {
    sentences[i] = sentence;
    i++;
    sentence = strtok(NULL, ".");
  }

  // Calculate the sentiment score for each sentence
  for (int i = 0; i < MAX_SENTENCES; i++) {
    // Tokenize the sentence into words
    char** words = tokenize_sentence(sentences[i]);

    // Calculate the sentiment score for the sentence
    int sentiment_score = calculate_sentiment_score(words);

    // Print the sentence and its sentiment score
    printf("%s: %d\n", sentences[i], sentiment_score);
  }
}

int main() {
  // Initialize the sentiment scores
  init_sentiment_scores();

  // Analyze the sentiment of the text
  analyze_sentiment("This is a great movie! I love it!");

  return 0;
}