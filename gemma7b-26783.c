//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
  char *words_ptr = text;
  int i = 0;
  Word *word = &words[i];

  // Split the text into words
  while (words_ptr) {
    char *word_start = words_ptr;
    words_ptr = strchr(words_ptr, ' ');

    // Create a new word if necessary
    if (word->word == NULL) {
      word->word = malloc(20);
      word->frequency = 0;
    }

    // Increment the frequency of the word
    word->frequency++;

    // Move to the next word
    if (words_ptr) {
      words_ptr++;
    }
  }
}

int main() {
  char text[] = "This is a sample text with many words. The words are repeated many times. Some words are spam words. Spam words are often used in unsolicited emails.";

  analyze_text(text);

  // Print the words and their frequencies
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}