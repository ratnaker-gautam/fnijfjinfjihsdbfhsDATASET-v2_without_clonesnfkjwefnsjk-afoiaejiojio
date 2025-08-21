//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENT_LEN 255

int sentiment_analyzer(char *sentence) {
  int sentiment = 0;
  int i = 0;
  char ch;

  // Iterate over the sentence to analyze sentiment
  while (sentence[i] != '\0') {
    ch = sentence[i];

    // Convert characters to lowercase and remove punctuation
    ch = tolower(ch) - 32;

    // Positive sentiment words
    if (ch >= 'a' && ch <= 'z') {
      sentiment++;
    }

    // Negative sentiment words
    else if (ch >= 'A' && ch <= 'Z') {
      sentiment--;
    }

    i++;
  }

  return sentiment;
}

int main() {
  char sentence[MAX_SENT_LEN];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENT_LEN, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = sentiment_analyzer(sentence);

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