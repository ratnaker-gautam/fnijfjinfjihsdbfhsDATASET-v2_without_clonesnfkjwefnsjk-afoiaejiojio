//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_WORD_LENGTH 20

void print_text(char *text);
void count_words(char *text);
void print_stats(char *text);

int main() {
  char text[MAX_LINE_LENGTH];

  printf("Enter a sentence or paragraph: ");
  fgets(text, MAX_LINE_LENGTH, stdin);

  print_text(text);
  count_words(text);
  print_stats(text);

  return 0;
}

void print_text(char *text) {
  printf("%s\n", text);
}

void count_words(char *text) {
  int i, word_count = 0;

  for (i = 0; text[i] != '\0'; i++) {
    if (isalpha(text[i])) {
      word_count++;
    }
  }

  printf("Number of words: %d\n", word_count);
}

void print_stats(char *text) {
  int i, j, word_count = 0;
  char word[MAX_WORD_LENGTH];

  for (i = 0; text[i] != '\0'; i++) {
    if (isalpha(text[i])) {
      word_count++;
      j = 0;
      while (text[i + j] != ' ' && text[i + j] != '\0') {
        word[j] = text[i + j];
        j++;
      }
      word[j] = '\0';
      printf("Word %d: %s\n", word_count, word);
      i += j - 1;
    }
  }
}