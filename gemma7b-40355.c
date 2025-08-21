//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_WORDS 10

typedef struct SentimentWord {
  char *word;
  int sentiment;
} SentimentWord;

SentimentWord words[MAX_SENTIMENT_WORDS] = {
  {"happy", 1},
  {"sad", -1},
  {"good", 1},
  {"bad", -1},
  {"excited", 1},
  {"tired", -1},
  {"angry", -1},
  {"joyful", 1},
  {"peaceful", 1},
  {"curious", 0}
};

int main() {
  char sentence[1024];

  printf("Enter a sentence: ");
  fgets(sentence, 1024, stdin);

  // Remove punctuation from the sentence
  char *p = sentence;
  while (*p) {
    if (ispunct(*p)) {
      *p = '\0';
    } else {
      p++;
    }
  }

  // Analyze the sentiment of the sentence
  int sentiment = 0;
  for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
    if (strstr(sentence, words[i].word) != NULL) {
      sentiment += words[i].sentiment;
    }
  }

  // Print the sentiment of the sentence
  if (sentiment > 0) {
    printf("The sentiment of the sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentiment of the sentence is negative.\n");
  } else {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}