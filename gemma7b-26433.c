//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SENTIMENT_ANALYSIS_KEY_WORDS "happy,sad,angry,excited,neutral"

char **split_string(char *str, int *num_words) {
  char **words = NULL;
  char *ptr = str;
  int i = 0;
  *num_words = 0;

  while (ptr) {
    char *word = strtok(ptr, ",");
    if (word) {
      words = realloc(words, (i + 1) * sizeof(char *));
      words[i] = word;
      i++;
      *num_words = i;
    }
    ptr = strchr(ptr, ',') + 1;
  }

  return words;
}

int sentiment_analysis(char *text) {
  int num_words = 0;
  char **words = split_string(text, &num_words);

  int sentiment = 0;
  for (int i = 0; i < num_words; i++) {
    char *word = words[i];
    if (strstr(SENTIMENT_ANALYSIS_KEY_WORDS, word)) {
      if (strcmp(word, "happy") == 0) {
        sentiment++;
      } else if (strcmp(word, "sad") == 0) {
        sentiment--;
      } else if (strcmp(word, "angry") == 0) {
        sentiment -= 2;
      } else if (strcmp(word, "excited") == 0) {
        sentiment++;
      }
    }
  }

  free(words);
  return sentiment;
}

int main() {
  char text[] = "I am happy today, but sad yesterday. I am angry at the world.";
  int sentiment = sentiment_analysis(text);

  if (sentiment > 0) {
    printf("The text is positive.\n");
  } else if (sentiment < 0) {
    printf("The text is negative.\n");
  } else {
    printf("The text is neutral.\n");
  }

  return 0;
}