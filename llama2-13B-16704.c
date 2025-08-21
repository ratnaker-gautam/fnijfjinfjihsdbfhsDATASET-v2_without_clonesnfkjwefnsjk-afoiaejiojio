//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 20

// The holy grail of text processing: the humble string
typedef char *string;

// A knightly struct to hold our precious words
struct word {
  char *text;
  int count;
};

// The holy book of words: a dynamic array of word structs
struct word *words;

// The quest for the perfect text begins
void process_text(string text) {
  // The holy grail of text length
  int length = strlen(text);

  // A noble knight's array of words
  words = calloc(MAX_WORDS, sizeof(struct word));

  // The sacred loop of text processing
  for (int i = 0; i < length; i++) {
    // A holy word is born!
    struct word *new_word = calloc(1, sizeof(struct word));

    // The word's text and count are written
    new_word->text = text + i;
    new_word->count = 1;

    // The word is added to the array of words
    words = realloc(words, (words->count + 1) * sizeof(struct word));
    words[words->count++] = *new_word;

    // A holy check for the maximum word length
    if (strlen(new_word->text) > MAX_LENGTH) {
      // The word is too long, it must be punished
      words[words->count - 1].count--;
    }
  }

  // The holy loop of word counting
  for (int i = 0; i < words->count; i++) {
    // The word's count is incremented
    words[i].count++;
  }
}

// The holy function of text printing
void print_text(string text) {
  // The holy loop of text printing
  for (int i = 0; i < words->count; i++) {
    // The word is printed with its count
    printf("%s (%d)\n", words[i].text, words[i].count);
  }
}

int main() {
  // The quest for the perfect text begins
  string text = "In the land of C, a knightly text processor was born.";
  process_text(text);

  // The holy function of text printing is called
  print_text(text);

  return 0;
}