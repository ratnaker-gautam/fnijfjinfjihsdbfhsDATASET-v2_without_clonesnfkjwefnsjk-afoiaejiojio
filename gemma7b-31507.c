//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 200

int main() {
  char text[MAX_SENTENCE_LENGTH];
  char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
  int numWords = 0;
  int i, j, k;

  printf("Enter text: ");
  fgets(text, MAX_SENTENCE_LENGTH, stdin);

  // Tokenize the text and store the words in the words array
  char *token = strtok(text, " ");
  while (token) {
    strcpy(words[numWords], token);
    numWords++;
    token = strtok(NULL, " ");
  }

  // Remove stop words and punctuation from the words array
  for (i = 0; i < numWords; i++) {
    for (j = 0; j < strlen(words[i]); j++) {
      if (ispunct(words[i][j]) || isalpha(words[i][j]) || words[i][j] == '\0') {
        words[i][j] = '\0';
      }
    }
  }

  // Create a dictionary of common spam words
  char spamWords[MAX_WORDS][MAX_SENTENCE_LENGTH] = {"free", "lottery", "miracle", "prize", "vacation"};

  // Check if the words in the text are in the spam dictionary
  for (k = 0; k < numWords; k++) {
    for (i = 0; i < MAX_WORDS; i++) {
      if (strcmp(words[k], spamWords[i]) == 0) {
        printf("Spam detected!\n");
        return 0;
      }
    }
  }

  // If no spam words are found, print a message
  printf("No spam detected.\n");

  return 0;
}