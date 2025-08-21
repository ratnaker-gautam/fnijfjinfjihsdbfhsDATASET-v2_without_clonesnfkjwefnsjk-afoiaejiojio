//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *text) {
  int positive_words = 0, negative_words = 0, neutral_words = 0;
  char *positive_words_array[] = {"happy", "joy", "good", "excellent", "wonderful"};
  char *negative_words_array[] = {"sad", "angry", "bad", "terrible", "awful"};
  char *neutral_words_array[] = {"neutral", "indifferent", "uncertain", "okay"};

  for (int i = 0; i < strlen(text); i++) {
    char word[20];
    word[0] = text[i];
    word[1] = '\0';

    if (strcmp(word, positive_words_array[0]) == 0 ||
        strcmp(word, positive_words_array[1]) == 0 ||
        strcmp(word, positive_words_array[2]) == 0 ||
        strcmp(word, positive_words_array[3]) == 0 ||
        strcmp(word, positive_words_array[4]) == 0) {
      positive_words++;
    } else if (strcmp(word, negative_words_array[0]) == 0 ||
             strcmp(word, negative_words_array[1]) == 0 ||
             strcmp(word, negative_words_array[2]) == 0 ||
             strcmp(word, negative_words_array[3]) == 0 ||
             strcmp(word, negative_words_array[4]) == 0) {
      negative_words++;
    } else if (strcmp(word, neutral_words_array[0]) == 0 ||
             strcmp(word, neutral_words_array[1]) == 0 ||
             strcmp(word, neutral_words_array[2]) == 0 ||
             strcmp(word, neutral_words_array[3]) == 0) {
      neutral_words++;
    }
  }

  return (positive_words - negative_words) * 2 + neutral_words;
}

int main() {
  char text[] = "I am very happy today. The weather is beautiful and I am enjoying my time.";
  int sentiment_score = sentiment_analysis(text);

  if (sentiment_score >= 0) {
    printf("The text has a positive sentiment.\n");
  } else {
    printf("The text has a negative sentiment.\n");
  }

  printf("The sentiment score is: %d\n", sentiment_score);

  return 0;
}