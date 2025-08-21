//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 200

int sentiment_analysis(char *sentence) {
  int sentiment_score = 0;
  char *words[] = {"good", "bad", "excellent", "terrible", "wonderful", "awful"};
  int i = 0;

  // Iterate over the list of words
  for (i = 0; i < 6; i++) {
    // Check if the word is in the sentence
    if (strstr(sentence, words[i]) != NULL) {
      // Assign a sentiment score based on the word
      switch (i) {
        case 0:
          sentiment_score += 3;
          break;
        case 1:
          sentiment_score -= 3;
          break;
        case 2:
          sentiment_score += 5;
          break;
        case 3:
          sentiment_score -= 5;
          break;
        case 4:
          sentiment_score += 4;
          break;
        case 5:
          sentiment_score -= 4;
          break;
      }
    }
  }

  return sentiment_score;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Sentiment analysis
  int sentiment_score = sentiment_analysis(sentence);

  // Display the sentiment score
  printf("Sentiment score: %d\n", sentiment_score);

  return 0;
}