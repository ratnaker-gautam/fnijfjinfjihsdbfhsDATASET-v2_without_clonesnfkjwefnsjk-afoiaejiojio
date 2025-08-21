//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment dictionary
typedef struct {
  char *word;
  int sentiment;
} SentimentEntry;

SentimentEntry sentimentDictionary[] = {
  {"good", 1},
  {"bad", -1},
  {"great", 2},
  {"terrible", -2},
  {"excellent", 3},
  {"awful", -3},
  {"amazing", 4},
  {"dreadful", -4},
  {"fantastic", 5},
  {"horrible", -5}
};

// Get the sentiment of a word
int getWordSentiment(char *word) {
  for (int i = 0; i < sizeof(sentimentDictionary) / sizeof(SentimentEntry); i++) {
    if (strcmp(word, sentimentDictionary[i].word) == 0) {
      return sentimentDictionary[i].sentiment;
    }
  }

  // Word not found in dictionary, return 0
  return 0;
}

// Get the sentiment of a sentence
int getSentenceSentiment(char *sentence) {
  int sentiment = 0;
  char *word = strtok(sentence, " ");

  while (word != NULL) {
    sentiment += getWordSentiment(word);
    word = strtok(NULL, " ");
  }

  return sentiment;
}

int main() {
  // Get the sentence from the user
  char sentence[100];
  printf("Enter a sentence: ");
  fgets(sentence, 100, stdin);

  // Get the sentiment of the sentence
  int sentiment = getSentenceSentiment(sentence);

  // Print the sentiment
  printf("The sentiment of the sentence is: %d\n", sentiment);

  return 0;
}