//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 255

int sentiment_analysis(char *sentence) {
  int positive_words_count = 0;
  int negative_words_count = 0;

  // Create an array of positive words
  char *positive_words[] = {"happy", "joy", "good", "excellent", "great", "wonderful", "fortunate", "pleased", "fortunate", "optimistic"};

  // Create an array of negative words
  char *negative_words[] = {"sad", "angry", "bad", "terrible", "awful", "frustrated", "depressed", "gloomy", "pessimistic", "hateful"};

  // Iterate over the sentence words
  char *word = strtok(sentence, " ");
  while (word) {
    // Check if the word is positive or negative
    for (int i = 0; i < 10; i++) {
      if (strcmp(word, positive_words[i]) == 0) {
        positive_words_count++;
      } else if (strcmp(word, negative_words[i]) == 0) {
        negative_words_count++;
      }
    }
    word = strtok(NULL, " ");
  }

  // Calculate the sentiment score
  int sentiment_score = (positive_words_count - negative_words_count) * 100;

  // Return the sentiment score
  return sentiment_score;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment_score = sentiment_analysis(sentence);

  // Print the sentiment score
  printf("The sentiment score is: %d", sentiment_score);

  return 0;
}