//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 500
#define MAX_WORD_LEN 100

int main() {
  // Array to store the words and their frequencies
  char *words[MAX_WORDS];
  int frequencies[MAX_WORDS];

  // Initialize the array with null pointers
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i] = NULL;
    frequencies[i] = 0;
  }

  // Read the input text
  char text[1000];
  printf("Enter the text: ");
  fgets(text, sizeof(text), stdin);

  // Tokenize the text into words
  char *token = strtok(text, " ");
  while (token != NULL) {
    // Convert the word to lowercase
    char *word = strdup(token);
    for (int i = 0; word[i] != '\0'; i++) {
      word[i] = tolower(word[i]);
    }

    // Find the word in the array of words
    int index = -1;
    for (int i = 0; i < MAX_WORDS; i++) {
      if (strcmp(word, words[i]) == 0) {
        index = i;
        break;
      }
    }

    // If the word is not found, add it to the array
    if (index == -1) {
      index = 0;
      while (words[index] != NULL) {
        index++;
      }
      words[index] = word;
    }

    // Increment the frequency of the word
    frequencies[index]++;

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Print the words and their frequencies
  printf("Word frequencies:\n");
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i] != NULL) {
      printf("%s: %d\n", words[i], frequencies[i]);
    }
  }

  // Free the memory allocated for the words
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i] != NULL) {
      free(words[i]);
    }
  }

  return 0;
}