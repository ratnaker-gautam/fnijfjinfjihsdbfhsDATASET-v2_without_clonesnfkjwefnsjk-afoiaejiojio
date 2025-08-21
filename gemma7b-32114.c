//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord {
  char *word;
  int sentiment;
} SentimentWord;

SentimentWord sentiment_words[MAX_SENTIMENT_WORDS] = {
  {"happy", 1},
  {"sad", -1},
  {"angry", -2},
  {"joyful", 2},
  {"peaceful", 0},
  {"excited", 2},
  {"worried", -1},
  {"confident", 2},
  {"doubtful", -1},
  {"optimistic", 2},
  {"pessimistic", -2},
  {"curious", 1},
  {"neutral", 0},
  {"ambivalent", 0},
  {"grateful", 1},
  {"resentful", -2},
  {"enraged", -2},
  {"hopeful", 2},
  {"desperate", -1},
  {"content", 0}
};

int main() {
  char text[1000];
  printf("Enter text: ");
  fgets(text, 1000, stdin);

  int sentiment_score = 0;
  for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
    if (strstr(text, sentiment_words[i].word)) {
      sentiment_score += sentiment_words[i].sentiment;
    }
  }

  printf("Sentiment score: %d\n", sentiment_score);

  return 0;
}