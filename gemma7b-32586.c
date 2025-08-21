//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTIMENT_LENGTH 256

int main() {
  char sentiment[MAX_SENTIMENT_LENGTH];
  int sentiment_length = 0;
  char word[MAX_SENTIMENT_LENGTH];
  int word_length = 0;
  int score = 0;

  printf("Enter a sentence: ");
  getline(sentiment, MAX_SENTIMENT_LENGTH, stdin);

  // Tokenize the sentence into words
  while (sentiment_length < strlen(sentiment) && isspace(sentiment[sentiment_length])) {
    word[word_length] = sentiment[sentiment_length];
    word_length++;
    sentiment_length++;
    word[word_length] = '\0';
  }

  // Analyze each word for sentiment
  for (int i = 0; i < word_length; i++) {
    if (isupper(word[i])) {
      word[i] = tolower(word[i]);
    }

    switch (word[i]) {
      case 'a':
      case 'e':
      case 'i':
      case 'o':
      case 'u':
        score++;
        break;
      case 'h':
      case 'n':
      case 'r':
      case 't':
      case 'y':
        score--;
        break;
      default:
        score = 0;
        break;
    }
  }

  // Print the sentiment score
  printf("Sentiment score: %d\n", score);

  return 0;
}