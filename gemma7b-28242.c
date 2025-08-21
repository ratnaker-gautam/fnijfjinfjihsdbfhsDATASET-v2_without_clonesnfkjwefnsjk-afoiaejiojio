//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char word[MAX_WORDS];
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
  char *words_ptr = strtok(text, " ");
  char word[MAX_WORDS];
  int i = 0;

  while (words_ptr) {
    strcpy(word, words_ptr);
    word_exists(word);
    words_ptr = strtok(NULL, " ");
  }
}

void word_exists(char *word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(words[i].word, word) == 0) {
      words[i].frequency++;
      return;
    }
  }

  Word new_word;
  strcpy(new_word.word, word);
  new_word.frequency = 1;
  insert_word(new_word);
}

void insert_word(Word word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word[0] == '\0') {
      words[i] = word;
      return;
    }
  }

  printf("Error: word list is full.\n");
}

int main() {
  char text[] = "This is a sample text with many words. The words are repeated many times. Some words are unique, but some words are not.";

  analyze_text(text);

  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].frequency > 1) {
      printf("%s occurs %d times.\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}