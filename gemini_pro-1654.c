//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SENTIMENT_POSITIVE 1
#define SENTIMENT_NEGATIVE -1
#define SENTIMENT_NEUTRAL 0

typedef struct {
  char *word;
  int sentiment;
} SentimentEntry;

SentimentEntry sentimentDB[] = {
  {"good", SENTIMENT_POSITIVE},
  {"bad", SENTIMENT_NEGATIVE},
  {"happy", SENTIMENT_POSITIVE},
  {"sad", SENTIMENT_NEGATIVE},
  {"love", SENTIMENT_POSITIVE},
  {"hate", SENTIMENT_NEGATIVE},
  {"beautiful", SENTIMENT_POSITIVE},
  {"ugly", SENTIMENT_NEGATIVE},
  {"amazing", SENTIMENT_POSITIVE},
  {"terrible", SENTIMENT_NEGATIVE}
};

int numSentimentEntries = sizeof(sentimentDB) / sizeof(SentimentEntry);

int getWordSentiment(char *word) {
  for (int i = 0; i < numSentimentEntries; i++) {
    if (strcmp(word, sentimentDB[i].word) == 0) {
      return sentimentDB[i].sentiment;
    }
  }
  return SENTIMENT_NEUTRAL;
}

int analyzeSentiment(char *text) {
  int sentiment = SENTIMENT_NEUTRAL;
  char *token = strtok(text, " ");
  while (token != NULL) {
    int wordSentiment = getWordSentiment(token);
    sentiment += wordSentiment;
    token = strtok(NULL, " ");
  }
  return sentiment;
}

int main() {
  char text[] = "This is a beautiful day!";
  int sentiment = analyzeSentiment(text);
  if (sentiment == SENTIMENT_POSITIVE) {
    printf("The sentiment of the text is positive.\n");
  } else if (sentiment == SENTIMENT_NEGATIVE) {
    printf("The sentiment of the text is negative.\n");
  } else {
    printf("The sentiment of the text is neutral.\n");
  }
  return 0;
}