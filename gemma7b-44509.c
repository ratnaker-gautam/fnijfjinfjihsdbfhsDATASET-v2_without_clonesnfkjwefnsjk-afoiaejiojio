//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20

typedef struct SpamWord {
  char word[MAX_WORD_LENGTH];
  int frequency;
} SpamWord;

SpamWord spamWords[1000];

void analyzeSpamWords() {
  FILE *fp = fopen("spam.txt", "r");
  if (fp == NULL) {
    return;
  }

  char line[1024];
  while (fgets(line, 1024, fp) != NULL) {
    char *word = strtok(line, " ");
    while (word) {
      int i = 0;
      for (; i < 1000; i++) {
        if (strcmp(word, spamWords[i].word) == 0) {
          spamWords[i].frequency++;
          break;
        }
      }

      if (i == 1000) {
        SpamWord newWord;
        strcpy(newWord.word, word);
        newWord.frequency = 1;
        spamWords[1000] = newWord;
      }

      word = strtok(NULL, " ");
    }
  }

  fclose(fp);
}

int main() {
  analyzeSpamWords();

  int i = 0;
  for (; i < 1000; i++) {
    if (spamWords[i].frequency > 5) {
      printf("%s has a frequency of %d\n", spamWords[i].word, spamWords[i].frequency);
    }
  }

  return 0;
}