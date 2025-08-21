//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence) {
  int sentiment = 0;
  int i = 0;
  char ch;

  // Iterate over the sentence and analyze each character
  while ((ch = sentence[i]) != '\0') {
    // Convert the character to lowercase and check if it is a vowel or a consonant
    if (islower(ch) && (ch >= 'a' && ch <= 'z')) {
      // Assign points based on the vowel's sentiment
      switch (ch) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
          sentiment++;
          break;
        case 'A':
        case 'E':
        case 'I':
        case 'O':
        case 'U':
          sentiment++;
          break;
      }
    }
    i++;
  }

  return sentiment;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = sentiment_analysis(sentence);

  // Print the sentiment score
  printf("Sentiment score: %d\n", sentiment);

  return 0;
}