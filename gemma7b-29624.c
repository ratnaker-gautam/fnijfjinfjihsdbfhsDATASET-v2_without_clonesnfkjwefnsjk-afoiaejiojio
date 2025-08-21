//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1024

typedef struct Word {
  char *word;
  int count;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
  char *ptr = text;
  Word *currWord = words;

  while (ptr) {
    char word[256];
    int i = 0;

    // Strip punctuation and lowercase
    while (*ptr && !isalnum(*ptr)) ptr++;
    ptr++;

    // Build the word
    while (isalnum(*ptr) && i < 256) {
      word[i] = *ptr;
      i++;
      ptr++;
    }
    word[i] = '\0';

    // Increment the word count
    for (currWord = words; currWord->word && strcmp(currWord->word, word) != 0; currWord++) {}
    if (!currWord->word) {
      currWord->word = malloc(strlen(word) + 1);
      strcpy(currWord->word, word);
      currWord->count = 1;
    } else {
      currWord->count++;
    }
  }

  // Print the results
  for (currWord = words; currWord->word; currWord++) {
    printf("%s: %d\n", currWord->word, currWord->count);
  }
}

int main() {
  analyze_text("This is a sample text with many words. Some words are repeated, while others are unique.");

  return 0;
}