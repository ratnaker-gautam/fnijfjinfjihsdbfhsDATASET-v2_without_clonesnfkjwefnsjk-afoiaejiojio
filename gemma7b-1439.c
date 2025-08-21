//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

char wordlist[MAX_WORDS][20];

void addWord(char *word) {
  int i = 0;
  for (i = 0; wordlist[i][0] != '\0'; i++) {
    if (strcmp(word, wordlist[i]) == 0) {
      return;
    }
  }

  strcpy(wordlist[i], word);
}

int main() {
  char message[2000];
  printf("Enter your message: ");
  fgets(message, 2000, stdin);

  char *words = strtok(message, " ");

  while (words) {
    addWord(words);
    words = strtok(NULL, " ");
  }

  int spamScore = 0;
  for (int i = 0; wordlist[i][0] != '\0'; i++) {
    if (strcmp(wordlist[i], "free") == 0) {
      spamScore++;
    }
    if (strcmp(wordlist[i], "lottery") == 0) {
      spamScore++;
    }
    if (strcmp(wordlist[i], "miracle") == 0) {
      spamScore++;
    }
  }

  if (spamScore > 0) {
    printf("WARNING: Your message contains suspicious words!\n");
  } else {
    printf("Your message is clean.\n");
  }

  return 0;
}