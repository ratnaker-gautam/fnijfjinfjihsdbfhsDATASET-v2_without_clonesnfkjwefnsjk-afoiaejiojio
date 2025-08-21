//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
  char* english;
  char* cat;
} Translation;

Translation translations[] = {
  {"Hello", "Meow"},
  {"Goodbye", "Purr"},
  {"Thank you", "Mrrrr"},
  {"I love you", "I purr for you"},
  {"You are beautiful", "You are a purrfect cat"},
  {"I am hungry", "Feed me"},
  {"I am thirsty", "Give me water"},
  {"I am tired", "Let me sleep"},
  {"I am bored", "Play with me"},
  {"I am happy", "I am purring"}
};

int num_translations = sizeof(translations) / sizeof(Translation);

char* translate_english_to_cat(char* english) {
  for (int i = 0; i < num_translations; i++) {
    if (strcmp(english, translations[i].english) == 0) {
      return translations[i].cat;
    }
  }

  return NULL;
}

char* translate_cat_to_english(char* cat) {
  for (int i = 0; i < num_translations; i++) {
    if (strcmp(cat, translations[i].cat) == 0) {
      return translations[i].english;
    }
  }

  return NULL;
}

int main() {
  char line[MAX_LINE_LENGTH];

  while (1) {
    printf("> ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    if (strcmp(line, "\n") == 0) {
      break;
    }

    char* cat_translation = translate_english_to_cat(line);

    if (cat_translation != NULL) {
      printf("%s", cat_translation);
    } else {
      printf("I don't know that word.");
    }
  }

  return 0;
}