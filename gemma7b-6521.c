//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence) {
  int sentiment = 0;
  char *words = sentence;
  char *word;

  // Tokenize the sentence into words
  word = strtok(words, " ");

  // Iterate over the words and count their sentiment
  while (word) {
    if (isupper(word[0])) {
      word = word + 1;
      continue;
    }

    if (strcmp(word, "very") == 0) {
      sentiment++;
    } else if (strcmp(word, "good") == 0) {
      sentiment++;
    } else if (strcmp(word, "excellent") == 0) {
      sentiment++;
    } else if (strcmp(word, "bad") == 0) {
      sentiment--;
    } else if (strcmp(word, "terrible") == 0) {
      sentiment--;
    } else if (strcmp(word, "awful") == 0) {
      sentiment--;
    }
    word = strtok(NULL, " ");
  }

  return sentiment;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  int sentiment = sentiment_analysis(sentence);

  if (sentiment > 0) {
    printf("The sentence has a positive sentiment.\n");
  } else if (sentiment < 0) {
    printf("The sentence has a negative sentiment.\n");
  } else {
    printf("The sentence has a neutral sentiment.\n");
  }

  return 0;
}