//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {

  // Define a function to analyze sentiment
  int sentiment_analysis(char *sentence) {
    // Convert the sentence to lowercase
    char *lower_sentence = malloc(strlen(sentence) + 1);
    strcpy(lower_sentence, sentence);
    sentence = lower_sentence;

    // Count the number of positive and negative words
    int positive_words = 0;
    int negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "good", "excellent", "wonderful"};
    char *negative_words_list[] = {"sad", "sadness", "bad", "terrible", "awful"};

    for (int i = 0; i < 5; i++) {
      if (strstr(sentence, positive_words_list[i]) != NULL) {
        positive_words++;
      }
    }

    for (int i = 0; i < 5; i++) {
      if (strstr(sentence, negative_words_list[i]) != NULL) {
        negative_words++;
      }
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100;

    // Free the memory allocated for the lower sentence
    free(lower_sentence);

    // Return the sentiment score
    return sentiment_score;
  }

  // Get the sentence to analyze
  char sentence[1000];
  printf("Enter a sentence: ");
  scanf("%s", sentence);

  // Analyze the sentiment of the sentence
  int sentiment_score = sentiment_analysis(sentence);

  // Print the sentiment score
  printf("The sentiment score for the sentence is: %d", sentiment_score);

  return 0;
}