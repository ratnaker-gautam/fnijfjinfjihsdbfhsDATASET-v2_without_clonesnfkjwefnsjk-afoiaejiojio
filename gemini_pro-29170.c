//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SENTIMENT_POSITIVE 1
#define SENTIMENT_NEGATIVE -1
#define SENTIMENT_NEUTRAL 0

// Define a struct to represent a word and its sentiment
typedef struct {
  char *word;
  int sentiment;
} WordSentiment;

// Create an array of WordSentiment structs to store our sentiment lexicon
WordSentiment sentiment_lexicon[] = {
  { "good", SENTIMENT_POSITIVE },
  { "bad", SENTIMENT_NEGATIVE },
  { "happy", SENTIMENT_POSITIVE },
  { "sad", SENTIMENT_NEGATIVE },
  { "love", SENTIMENT_POSITIVE },
  { "hate", SENTIMENT_NEGATIVE },
  // ... add more words and their sentiments here
};

// Get the sentiment of a given word
int get_word_sentiment(char *word) {
  for (int i = 0; i < sizeof(sentiment_lexicon) / sizeof(WordSentiment); i++) {
    if (strcmp(word, sentiment_lexicon[i].word) == 0) {
      return sentiment_lexicon[i].sentiment;
    }
  }

  // If the word is not found in the lexicon, return neutral sentiment
  return SENTIMENT_NEUTRAL;
}

// Get the sentiment of a given sentence
int get_sentence_sentiment(char *sentence) {
  // Tokenize the sentence into words
  char *token = strtok(sentence, " ");
  int sentiment = SENTIMENT_NEUTRAL;

  while (token != NULL) {
    // Get the sentiment of the current word
    int word_sentiment = get_word_sentiment(token);

    // Update the sentence sentiment based on the word sentiment
    if (word_sentiment == SENTIMENT_POSITIVE) {
      sentiment = SENTIMENT_POSITIVE;
    } else if (word_sentiment == SENTIMENT_NEGATIVE) {
      sentiment = SENTIMENT_NEGATIVE;
    }

    // Move to the next word
    token = strtok(NULL, " ");
  }

  return sentiment;
}

int main() {
  // Get the input sentence from the user
  char sentence[100];
  printf("Enter a sentence: ");
  fgets(sentence, 100, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = get_sentence_sentiment(sentence);

  // Print the sentiment of the sentence
  if (sentiment == SENTIMENT_POSITIVE) {
    printf("The sentence is positive.\n");
  } else if (sentiment == SENTIMENT_NEGATIVE) {
    printf("The sentence is negative.\n");
  } else {
    printf("The sentence is neutral.\n");
  }

  return 0;
}