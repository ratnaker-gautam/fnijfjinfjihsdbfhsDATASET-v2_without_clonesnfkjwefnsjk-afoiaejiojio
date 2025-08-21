//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

void replace_words(char *text) {
  char *word, *new_word;
  int i, j;

  for (i = 0; text[i] != '\0'; i++) {
    if (text[i] == 'a') {
      word = "alien";
      new_word = "alienated";
    } else if (text[i] == 'b') {
      word = "beautiful";
      new_word = "beautilicious";
    } else if (text[i] == 'c') {
      word = "cool";
      new_word = "coolio";
    } else {
      continue;
    }

    j = 0;
    while (text[i + j] != '\0') {
      if (text[i + j] == ' ' || text[i + j] == '\t') {
        j++;
      }
    }

    strcpy(text + i, new_word);
    text[i + j] = '\0';
  }
}

int main() {
  char text[MAX_LINE_LENGTH];

  printf("Enter a sentence: ");
  fgets(text, MAX_LINE_LENGTH, stdin);

  replace_words(text);

  printf("Modified sentence: %s\n", text);

  return 0;
}