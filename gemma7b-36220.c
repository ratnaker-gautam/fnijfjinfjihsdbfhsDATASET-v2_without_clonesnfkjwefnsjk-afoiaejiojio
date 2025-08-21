//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[1024];
  printf("Enter a sentence: ");
  fgets(str, 1024, stdin);

  int sentiment = sentiment_analysis(str);

  switch (sentiment) {
    case 0:
      printf("Neutral\n");
      break;
    case 1:
      printf("Positive\n");
      break;
    case -1:
      printf("Negative\n");
      break;
  }

  return 0;
}

int sentiment_analysis(char *str) {
  int count = 0;
  char *word = strtok(str, " ");

  while (word) {
    if (is_positive_word(word) || is_negative_word(word)) {
      count++;
    }
    word = strtok(NULL, " ");
  }

  return count;
}

int is_positive_word(char *word) {
  char *positive_words[] = {"happy", "joy", "good", "excellent", "amazing"};

  for (int i = 0; i < 5; i++) {
    if (strcmp(word, positive_words[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int is_negative_word(char *word) {
  char *negative_words[] = {"sad", "angry", "bad", "terrible", "awful"};

  for (int i = 0; i < 5; i++) {
    if (strcmp(word, negative_words[i]) == 0) {
      return -1;
    }
  }

  return 0;
}