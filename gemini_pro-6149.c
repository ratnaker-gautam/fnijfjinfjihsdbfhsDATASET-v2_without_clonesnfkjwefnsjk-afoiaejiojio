//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
  char *english;
  char *cat;
} Translation;

Translation translations[] = {
  {"hello", "meow"},
  {"goodbye", "purr"},
  {"thank you", "mrrow"},
  {"please", "nya"},
  {"yes", "mew"},
  {"no", "mrr"},
  {"I love you", "purr purr"},
  {"you are beautiful", "meow meow"},
  {"you are smart", "nya nya"},
  {"you are funny", "mew mew"},
  {"I am happy", "purr purr"},
  {"I am sad", "mrr mrr"},
  {"I am angry", "hiss hiss"},
  {"I am scared", "meow meow"}
};

int num_translations = sizeof(translations) / sizeof(Translation);

char *translate_to_cat(char *english) {
  for (int i = 0; i < num_translations; i++) {
    if (strcmp(english, translations[i].english) == 0) {
      return translations[i].cat;
    }
  }

  return NULL;
}

char *translate_to_english(char *cat) {
  for (int i = 0; i < num_translations; i++) {
    if (strcmp(cat, translations[i].cat) == 0) {
      return translations[i].english;
    }
  }

  return NULL;
}

int main() {
  char line[MAX_LINE_LENGTH];

  printf("Enter a sentence in English: ");
  fgets(line, MAX_LINE_LENGTH, stdin);

  char *cat_translation = translate_to_cat(line);
  if (cat_translation != NULL) {
    printf("Cat translation: %s\n", cat_translation);
  } else {
    printf("No translation found for \"%s\"\n", line);
  }

  printf("Enter a sentence in Cat: ");
  fgets(line, MAX_LINE_LENGTH, stdin);

  char *english_translation = translate_to_english(line);
  if (english_translation != NULL) {
    printf("English translation: %s\n", english_translation);
  } else {
    printf("No translation found for \"%s\"\n", line);
  }

  return 0;
}