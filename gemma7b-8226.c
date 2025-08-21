//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 255

int sentiment_analysis(char *sentence) {
  int sentiment = 0;
  char *words[MAX_SENTENCE_LENGTH];
  char *puncts = ".?!";

  // Tokenize the sentence
  words[0] = strtok(sentence, puncts);
  int i = 1;
  while (words[i - 1] != NULL) {
    words[i] = strtok(NULL, puncts);
    i++;
  }

  // Analyze the sentiment of each word
  for (i = 0; words[i] != NULL; i++) {
    if (strcmp(words[i], "good") == 0) {
      sentiment++;
    } else if (strcmp(words[i], "bad") == 0) {
      sentiment--;
    } else if (strcmp(words[i], "happy") == 0) {
      sentiment++;
    } else if (strcmp(words[i], "sad") == 0) {
      sentiment--;
    }
  }

  // Return the overall sentiment
  return sentiment;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  int sentiment = sentiment_analysis(sentence);

  if (sentiment > 0) {
    printf("The sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentence is negative.\n");
  } else {
    printf("The sentence is neutral.\n");
  }

  return 0;
}