//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Cat Language dictionary
char *cat_dictionary[] = {
  "meow", "food",
  "purr", "water",
  "hiss", "toy",
  "scratch", "treat"
};

// Define the English Language dictionary
char *english_dictionary[] = {
  "Hello", "Food",
  "Purr", "Water",
  "Hiss", "Toy",
  "Scratch", "Treat"
};

// Translate a Cat Language word to English
char *cat_to_english(char *cat_word) {
  int i;
  for (i = 0; i < sizeof(cat_dictionary) / sizeof(char *); i++) {
    if (strcmp(cat_word, cat_dictionary[i]) == 0) {
      return english_dictionary[i];
    }
  }

  return NULL;
}

// Translate an English word to Cat Language
char *english_to_cat(char *english_word) {
  int i;
  for (i = 0; i < sizeof(english_dictionary) / sizeof(char *); i++) {
    if (strcmp(english_word, english_dictionary[i]) == 0) {
      return cat_dictionary[i];
    }
  }

  return NULL;
}

// Main function
int main() {
  char *cat_phrase = "meow purr hiss scratch";
  char *english_phrase = "Hello Purr Water Treat";

  // Translate the Cat Language phrase to English
  char *translated_english_phrase = cat_to_english(cat_phrase);
  printf("Cat Language Phrase: %s\n", cat_phrase);
  printf("Translated English Phrase: %s\n", translated_english_phrase);

  // Translate the English phrase to Cat Language
  char *translated_cat_phrase = english_to_cat(english_phrase);
  printf("English Phrase: %s\n", english_phrase);
  printf("Translated Cat Phrase: %s\n", translated_cat_phrase);

  return 0;
}