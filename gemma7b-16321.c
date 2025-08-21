//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: expert-level
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyzeText(char *text) {
  char *wordsPtr = text;
  Word *wordPtr = words;

  while (wordsPtr) {
    char word[20];
    int i = 0;

    wordPtr->word = word;
    wordPtr->frequency = 0;

    while (wordsPtr && *wordsPtr != '\0') {
      if (*wordsPtr >= 'a' && *wordsPtr <= 'z') {
        word[i++] = *wordsPtr;
      } else if (i > 0) {
        wordPtr++;
        wordsPtr++;
      }
    }

    wordPtr->word = NULL;
  }

  return;
}

int main() {
  char text[] = "This is a sample text with many words. Some words are repeated, while others are unique. The text also contains some spam words, such as 'miracle' and 'free'.";

  analyzeText(text);

  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s - %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}