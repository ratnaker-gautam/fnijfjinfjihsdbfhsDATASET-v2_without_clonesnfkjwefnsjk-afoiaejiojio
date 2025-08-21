//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

int main() {
  char text[MAX_WORDS];
  char words[MAX_WORDS][20];
  int numWords = 0;
  char *ptr;

  printf("Enter text: ");
  fgets(text, MAX_WORDS, stdin);

  ptr = text;
  while (ptr) {
    char word[20];
    word[0] = '\0';
    int i = 0;
    while (isalnum(*ptr) && i < 20) {
      word[i] = *ptr;
      ptr++;
      i++;
    }
    if (word[0] != '\0') {
      strcpy(words[numWords], word);
      numWords++;
    }
  }

  int spamScore = 0;
  for (int i = 0; i < numWords; i++) {
    if (strcmp(words[i], "free") == 0) {
      spamScore++;
    }
    if (strcmp(words[i], "lottery") == 0) {
      spamScore++;
    }
    if (strcmp(words[i], "prize") == 0) {
      spamScore++;
    }
  }

  if (spamScore > 0) {
    printf("Warning: Your text may contain spam.\n");
  } else {
    printf("No spam detected.\n");
  }

  return 0;
}