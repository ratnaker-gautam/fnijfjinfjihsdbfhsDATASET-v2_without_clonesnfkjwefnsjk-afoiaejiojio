//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

int main() {
  // Get the input text
  char text[10000];
  printf("Enter your text:\n");
  fgets(text, 10000, stdin);

  // Tokenize the text into words
  char *words[MAX_WORDS];
  int num_words = 0;
  char *word = strtok(text, " ");
  while (word != NULL) {
    words[num_words++] = word;
    word = strtok(NULL, " ");
  }

  // Create a hash table to store the word counts
  WordCount hash_table[MAX_WORDS];
  for (int i = 0; i < MAX_WORDS; i++) {
    strcpy(hash_table[i].word, "");
    hash_table[i].count = 0;
  }

  // Count the occurrences of each word
  for (int i = 0; i < num_words; i++) {
    int found = 0;
    for (int j = 0; j < MAX_WORDS; j++) {
      if (strcmp(words[i], hash_table[j].word) == 0) {
        hash_table[j].count++;
        found = 1;
        break;
      }
    }
    if (!found) {
      strcpy(hash_table[num_words++].word, words[i]);
      hash_table[num_words - 1].count = 1;
    }
  }

  // Sort the hash table by word count
  for (int i = 0; i < num_words - 1; i++) {
    for (int j = i + 1; j < num_words; j++) {
      if (hash_table[i].count < hash_table[j].count) {
        WordCount temp = hash_table[i];
        hash_table[i] = hash_table[j];
        hash_table[j] = temp;
      }
    }
  }

  // Print the word counts
  printf("Word Frequency Count:\n");
  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", hash_table[i].word, hash_table[i].count);
  }

  return 0;
}