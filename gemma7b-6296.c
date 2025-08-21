//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100

int main() {

  char text[MAX_WORDS];
  printf("Enter text: ");
  fgets(text, MAX_WORDS, stdin);

  char words[MAX_WORDS][MAX_WORDS];
  int word_count = 0;

  // Tokenize the text
  char *token = strtok(text, " ");
  while (token) {
    strcpy(words[word_count], token);
    word_count++;
    token = strtok(NULL, " ");
  }

  // Analyze the sentiment of each word
  int sentiment[MAX_WORDS] = {0};
  for (int i = 0; i < word_count; i++) {
    if (strcmp(words[i], "happy") == 0) {
      sentiment[i] = 1;
    } else if (strcmp(words[i], "sad") == 0) {
      sentiment[i] = -1;
    } else {
      sentiment[i] = 0;
    }
  }

  // Calculate the overall sentiment of the text
  int overall_sentiment = 0;
  for (int i = 0; i < word_count; i++) {
    overall_sentiment += sentiment[i];
  }

  // Print the overall sentiment
  printf("Overall sentiment: ");
  if (overall_sentiment > 0) {
    printf("Positive\n");
  } else if (overall_sentiment < 0) {
    printf("Negative\n");
  } else {
    printf("Neutral\n");
  }

  return 0;
}