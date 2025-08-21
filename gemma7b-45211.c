//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SENTIMENT_WORDS 100

typedef struct SentimentWord {
  char *word;
  int sentiment;
} SentimentWord;

SentimentWord sentimentWords[MAX_SENTIMENT_WORDS];

void initializeSentimentWords() {
  sentimentWords[0].word = "Happy";
  sentimentWords[0].sentiment = 1;

  sentimentWords[1].word = "Sad";
  sentimentWords[1].sentiment = -1;

  sentimentWords[2].word = "Angry";
  sentimentWords[2].sentiment = -2;

  sentimentWords[3].word = "Surprised";
  sentimentWords[3].sentiment = 2;

  sentimentWords[4].word = "Excited";
  sentimentWords[4].sentiment = 3;

  // Add more words...
}

int analyzeSentiment(char *sentence) {
  initializeSentimentWords();

  int sentimentScore = 0;
  for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
    if (strstr(sentence, sentimentWords[i].word) != NULL) {
      sentimentScore += sentimentWords[i].sentiment;
    }
  }

  return sentimentScore;
}

int main() {
  char *sentence = "I am happy and excited about this program.";

  int sentimentScore = analyzeSentiment(sentence);

  if (sentimentScore > 0) {
    printf("The sentiment of the sentence is positive.\n");
  } else if (sentimentScore < 0) {
    printf("The sentiment of the sentence is negative.\n");
  } else {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}