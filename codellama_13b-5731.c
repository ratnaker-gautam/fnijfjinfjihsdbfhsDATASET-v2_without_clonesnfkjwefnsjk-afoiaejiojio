//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 16

struct word_count {
  char word[MAX_WORD_LEN];
  int count;
};

int main() {
  char line[MAX_LINE_LEN];
  char word[MAX_WORD_LEN];
  int line_len, word_len, i, j;
  int word_count;
  struct word_count words[MAX_WORD_LEN];

  word_count = 0;

  while (fgets(line, MAX_LINE_LEN, stdin)) {
    line_len = strlen(line);
    for (i = 0; i < line_len; i++) {
      if (isspace(line[i])) {
        continue;
      }
      j = 0;
      while (!isspace(line[i]) && !isblank(line[i]) && i < line_len) {
        word[j] = line[i];
        j++;
        i++;
      }
      word[j] = '\0';
      word_len = strlen(word);
      for (j = 0; j < word_count; j++) {
        if (strcmp(words[j].word, word) == 0) {
          words[j].count++;
          break;
        }
      }
      if (j == word_count) {
        strcpy(words[word_count].word, word);
        words[word_count].count = 1;
        word_count++;
      }
    }
  }

  for (i = 0; i < word_count; i++) {
    printf("%s\t%d\n", words[i].word, words[i].count);
  }

  return 0;
}