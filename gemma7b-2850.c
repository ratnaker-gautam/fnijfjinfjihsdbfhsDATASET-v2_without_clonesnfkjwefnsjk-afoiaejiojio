//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
  char *ptr = text;
  char word[MAX_WORDS];
  int i = 0;

  while (ptr && *ptr) {
    word[i] = *ptr;
    i++;

    if (i >= MAX_WORDS) {
      break;
    }

    ptr++;

    if (word[0] != '\0') {
      Word newWord;
      newWord.word = strdup(word);
      newWord.frequency = 1;

      insert_word(newWord);
    }
  }
}

void insert_word(Word word) {
  int i = 0;

  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word == NULL) {
      words[i] = word;
      return;
    }

    if (strcmp(words[i].word, word.word) == 0) {
      words[i].frequency++;
      return;
    }
  }

  // Should never reach here
  printf("Error inserting word: %s\n", word.word);
}

int main() {
  char *text = "This is a sample text with a lot of spam words, such as buy, sell, and make money.";

  analyze_text(text);

  int i = 0;
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}