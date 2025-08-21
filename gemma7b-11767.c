//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024

int sentiment_analysis(char *sentence) {
  int sentiment = 0;
  int i = 0;
  char word[MAX_SENTENCE_LENGTH];

  // Extract words from the sentence
  while (sentence[i] != '\0') {
    word[i] = sentence[i];
    i++;
    if (isspace(sentence[i]) || sentence[i] == '\0') {
      word[i] = '\0';
      // Analyze the word
      if (strcmp(word, "good") == 0) {
        sentiment++;
      } else if (strcmp(word, "bad") == 0) {
        sentiment--;
      } else if (strcmp(word, "happy") == 0) {
        sentiment++;
      } else if (strcmp(word, "sad") == 0) {
        sentiment--;
      }
    }
  }

  return sentiment;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = sentiment_analysis(sentence);

  // Print the sentiment
  if (sentiment > 0) {
    printf("The sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentence is negative.\n");
  } else {
    printf("The sentence is neutral.\n");
  }

  return 0;
}