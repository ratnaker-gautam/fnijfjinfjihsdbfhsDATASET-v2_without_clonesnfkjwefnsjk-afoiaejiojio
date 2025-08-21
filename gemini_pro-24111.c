//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#include <complex.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

char* words[MAX_WORDS];
int word_lengths[MAX_WORDS];
int word_counts[MAX_WORDS];

void load_words() {
  FILE* file = fopen("words.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(1);
  }

  char line[MAX_WORD_LENGTH];
  int i = 0;
  while (fgets(line, MAX_WORD_LENGTH, file)) {
    words[i] = strdup(line);
    word_lengths[i] = strlen(words[i]);
    word_counts[i] = 0;
    i++;
  }

  fclose(file);
}

void process_text(char* text) {
  char* word = strtok(text, " ");
  while (word != NULL) {
    bool found = false;
    for (int i = 0; i < MAX_WORDS; i++) {
      if (strcmp(word, words[i]) == 0) {
        word_counts[i]++;
        found = true;
        break;
      }
    }

    if (!found) {
      printf("Unknown word: %s\n", word);
    }

    word = strtok(NULL, " ");
  }
}

void print_results() {
  for (int i = 0; i < MAX_WORDS; i++) {
    printf("%s: %d\n", words[i], word_counts[i]);
  }
}

int main() {
  load_words();

  char* text = "The quick brown fox jumped over the lazy dog.";

  process_text(text);

  print_results();

  return 0;
}