//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 200

int main() {
  char text[MAX_SENTENCE_LENGTH];
  char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
  int numWords = 0;
  int i, j, k;

  // Get the text from the user
  printf("Enter text: ");
  fgets(text, MAX_SENTENCE_LENGTH, stdin);

  // Split the text into words
  char *p = text;
  while (p) {
    char word[MAX_SENTENCE_LENGTH];
    p = strchr(p, ' ') ? strchr(p, ' ') : NULL;
    if (p) {
      word[0] = '\0';
      strcpy(words[numWords], word);
      numWords++;
    } else {
      word[0] = '\0';
      strcpy(words[numWords], text);
      numWords++;
    }
  }

  // Analyze the words
  for (i = 0; i < numWords; i++) {
    int wordLength = strlen(words[i]);
    for (j = 0; j < wordLength; j++) {
      if (isupper(words[i][j])) {
        words[i][j] = tolower(words[i][j]);
      }
    }

    // Check if the word is a spam word
    for (k = 0; k < MAX_WORDS; k++) {
      if (strcmp(words[i], words[k]) == 0) {
        printf("%s is a spam word.\n", words[i]);
      }
    }
  }

  return 0;
}