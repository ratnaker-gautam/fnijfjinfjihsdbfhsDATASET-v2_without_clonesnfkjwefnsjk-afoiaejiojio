//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

int main() {
  char text[MAX_SIZE];
  printf("Enter text: ");
  fgets(text, MAX_SIZE, stdin);

  char sentiment[MAX_SIZE];
   SentimentAnalysis(text, sentiment);

  printf("Sentiment: %s\n", sentiment);

  return 0;
}

void SentimentAnalysis(char *text, char *sentiment) {
  int positive_words = 0;
  int negative_words = 0;
  int neutral_words = 0;

  char *positive_words_list[] = {"happy", "joy", "love", "good", "excellent"};
  char *negative_words_list[] = {"sad", "hate", "angry", "bad", "terrible"};
  char *neutral_words_list[] = {"neutral", "indifferent", "okay", "fine", "mild"};

  // Iterate over the text and count the number of positive, negative, and neutral words
  for (int i = 0; i < MAX_SIZE; i++) {
    if (text[i] != '\0') {
      for (int j = 0; j < 5; j++) {
        if (strcmp(text + i, positive_words_list[j]) == 0) {
          positive_words++;
        } else if (strcmp(text + i, negative_words_list[j]) == 0) {
          negative_words++;
        } else if (strcmp(text + i, neutral_words_list[j]) == 0) {
          neutral_words++;
        }
      }
    }
  }

  // Calculate the sentiment based on the number of positive, negative, and neutral words
  if (positive_words > negative_words) {
    sentiment = "Positive";
  } else if (negative_words > positive_words) {
    sentiment = "Negative";
  } else {
    sentiment = "Neutral";
  }
}