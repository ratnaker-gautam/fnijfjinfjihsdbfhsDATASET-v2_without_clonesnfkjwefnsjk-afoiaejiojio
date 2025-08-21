//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SUMMARY_LENGTH 200

typedef struct {
  char word[MAX_WORD_LENGTH];
  int frequency;
} Word;

Word* words;
int num_words;

void read_words(char* text) {
  int i, j;
  char* word;
  int word_length;

  num_words = 0;

  for (i = 0; i < strlen(text); i++) {
    if (text[i] == ' ' || text[i] == '\n') {
      word = &text[i - word_length];
      words[num_words].frequency++;
      num_words++;
      word_length = 0;
    } else {
      word_length++;
    }
  }
}

void print_summary() {
  int i, j;
  char* summary;
  int summary_length;

  summary = malloc(MAX_SUMMARY_LENGTH * sizeof(char));

  for (i = 0; i < num_words; i++) {
    if (words[i].frequency > 1) {
      strcat(summary, words[i].word);
      strcat(summary, " ");
      summary_length += strlen(words[i].word) + 1;
    }
  }

  printf("%s\n", summary);
}

int main() {
  char* text = "The quick brown fox jumps over the lazy dog.";
  read_words(text);
  print_summary();
  return 0;
}