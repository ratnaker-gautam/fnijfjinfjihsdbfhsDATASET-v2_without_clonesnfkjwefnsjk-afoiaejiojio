//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: happy
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence) {
  int positive_words = 0, negative_words = 0, neutral_words = 0;
  char *positive_words_array[] = {"happy", "joy", "good", "excellent", "great"};
  char *negative_words_array[] = {"sad", "angry", "bad", "terrible", "awful"};
  char *neutral_words_array[] = {"neutral", "okay", "fine", "mild", "moderate"};

  // Iterate over the sentence words
  char *word = strtok(sentence, " ");
  while (word) {
    // Check if the word is a positive word
    for (int i = 0; i < sizeof(positive_words_array) / sizeof(char *); i++) {
      if (strcmp(word, positive_words_array[i]) == 0) {
        positive_words++;
      }
    }

    // Check if the word is a negative word
    for (int i = 0; i < sizeof(negative_words_array) / sizeof(char *); i++) {
      if (strcmp(word, negative_words_array[i]) == 0) {
        negative_words++;
      }
    }

    // Check if the word is a neutral word
    for (int i = 0; i < sizeof(neutral_words_array) / sizeof(char *); i++) {
      if (strcmp(word, neutral_words_array[i]) == 0) {
        neutral_words++;
      }
    }

    word = strtok(NULL, " ");
  }

  // Calculate the sentiment score
  int sentiment_score = (positive_words - negative_words) * 100 / (positive_words + negative_words);

  // Return the sentiment score
  return sentiment_score;
}

int main() {
  char sentence[] = "I am happy and excited about this project.";
  int sentiment_score = sentiment_analysis(sentence);

  // Print the sentiment score
  printf("The sentiment score for the sentence is: %d", sentiment_score);

  return 0;
}