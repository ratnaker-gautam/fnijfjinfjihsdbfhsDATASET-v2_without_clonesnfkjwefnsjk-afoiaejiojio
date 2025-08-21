//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CatLanguageWord {
  char word[MAX_BUFFER_SIZE];
  int meaning;
} CatLanguageWord;

CatLanguageWord cat_language_words[] = {
  {"Meow", 1},
  {"Purr", 2},
  {"Meowster", 3},
  {"Kitten", 4},
  {"Fluff", 5}
};

int translate_cat_language(char *phrase) {
  int i = 0;
  int length = strlen(phrase);
  char translated_phrase[MAX_BUFFER_SIZE];
  translated_phrase[0] = '\0';

  for (i = 0; i < length; i++) {
    char word[MAX_BUFFER_SIZE];
    word[0] = phrase[i];
    word[1] = '\0';

    int meaning = translate_word(word);

    if (meaning) {
      char translated_word[MAX_BUFFER_SIZE];
      translated_word[0] = '\0';

      switch (meaning) {
        case 1:
          strcat(translated_phrase, "Meow ");
          break;
        case 2:
          strcat(translated_phrase, "Purr ");
          break;
        case 3:
          strcat(translated_phrase, "Meowster ");
          break;
        case 4:
          strcat(translated_phrase, "Kitten ");
          break;
        case 5:
          strcat(translated_phrase, "Fluff ");
          break;
      }
    } else {
      strcat(translated_phrase, word);
    }
  }

  return strlen(translated_phrase);
}

int translate_word(char *word) {
  int i = 0;
  for (i = 0; i < 5; i++) {
    if (strcmp(word, cat_language_words[i].word) == 0) {
      return cat_language_words[i].meaning;
    }
  }

  return 0;
}

int main() {
  char *phrase = "Meowster Fluff kitten purred";
  int length = translate_cat_language(phrase);

  printf("Translated phrase: %s", phrase);
  printf("\nTranslated length: %d", length);

  return 0;
}