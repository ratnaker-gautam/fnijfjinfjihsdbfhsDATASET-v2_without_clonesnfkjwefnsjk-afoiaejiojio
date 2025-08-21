//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct Word {
  char word[20];
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
  char *words_ptr = text;
  int word_count = 0;

  // Tokenize the text into words
  while (words_ptr) {
    char word[20] = "";
    int i = 0;

    // Extract the word
    for (; isalpha(words_ptr[i]) && i < 20; i++) {
      word[i] = words_ptr[i];
    }

    // Add the word to the list
    Word new_word = { word, 1 };
    insert_word(new_word);

    // Increment the word count
    word_count++;

    // Move to the next word
    words_ptr += word_count;
  }
}

void insert_word(Word word) {
  int i = 0;
  for (; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {}

  // Insert the word into the list
  words[i] = word;
}

int main() {
  char text[] = "This is a sample text with many spam words, such as free, miracle, and offer.";

  analyze_text(text);

  // Print the list of words
  for (int i = 0; words[i].word[0] != '\0'; i++) {
    printf("%s: %d\n", words[i].word, words[i].frequency);
  }

  return 0;
}