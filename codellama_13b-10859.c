//Code Llama-13B DATASET v1.0 Category: Alien Language Translator ; Style: optimized
// Alien Language Translator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20

// Structure to represent an alien word
typedef struct {
  char word[MAX_WORD_LENGTH];
  int index;
} AlienWord;

// Function to translate an alien word to English
void translate_word(AlienWord *word) {
  switch (word->index) {
    case 0:
      strcpy(word->word, "Hello");
      break;
    case 1:
      strcpy(word->word, "Goodbye");
      break;
    case 2:
      strcpy(word->word, "Thank you");
      break;
    case 3:
      strcpy(word->word, "You're welcome");
      break;
    default:
      strcpy(word->word, "I don't understand");
      break;
  }
}

// Main function
int main() {
  // Initialize alien words
  AlienWord alien_words[4] = {{.word = "Xylox", .index = 0},
                              {.word = "Xaxox", .index = 1},
                              {.word = "Talox", .index = 2},
                              {.word = "Zulax", .index = 3}};

  // Translate alien words
  for (int i = 0; i < 4; i++) {
    translate_word(&alien_words[i]);
  }

  // Print translated words
  for (int i = 0; i < 4; i++) {
    printf("%s\n", alien_words[i].word);
  }

  return 0;
}