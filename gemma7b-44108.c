//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WORDS 1000

int main() {
  char text[MAX_WORDS];
  printf("Enter text: ");
  fgets(text, MAX_WORDS, stdin);

  // Tokenize the text
  char *words[MAX_WORDS];
  int num_words = tokenize(text, words);

  // Calculate word frequencies
  int word_frequencies[MAX_WORDS];
  calculate_word_frequencies(words, num_words, word_frequencies);

  // Print the word frequencies
  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", words[i], word_frequencies[i]);
  }

  return 0;
}

int tokenize(char *text, char **words) {
  // Split the text into words
  char *ptr = text;
  int num_words = 0;
  while (ptr) {
    char *word = strsep(ptr, " \t\n");
    if (word) {
      words[num_words++] = word;
      ptr = word + 1;
    } else {
      ptr = NULL;
    }
  }

  return num_words;
}

void calculate_word_frequencies(char **words, int num_words, int *word_frequencies) {
  // Calculate the frequency of each word
  for (int i = 0; i < num_words; i++) {
    word_frequencies[i] = 0;
    for (int j = 0; j < num_words; j++) {
      if (words[i] == words[j]) {
        word_frequencies[i]++;
      }
    }
  }
}