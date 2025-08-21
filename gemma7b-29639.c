//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence) {
  int sentiment = 0;
  char *words[MAX_SENTENCE_LENGTH];
  char *puncts = "!.?!";
  int i, j;

  // Tokenize the sentence
  words[0] = strtok(sentence, puncts);
  i = 1;
  while (words[i - 1] != NULL) {
    words[i] = strtok(NULL, puncts);
    i++;
  }

  // Analyze the sentiment of each word
  for (j = 0; words[j] != NULL; j++) {
    if (strcmp(words[j], "happy") == 0) {
      sentiment++;
    } else if (strcmp(words[j], "sad") == 0) {
      sentiment--;
    } else if (strcmp(words[j], "angry") == 0) {
      sentiment -= 2;
    }
  }

  // Return the overall sentiment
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
    printf("The sentiment of the sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentiment of the sentence is negative.\n");
  } else {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}