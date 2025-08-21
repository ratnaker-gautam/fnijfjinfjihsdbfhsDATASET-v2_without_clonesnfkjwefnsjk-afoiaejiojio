//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 20
#define MAX_SENTENCE_SIZE 100

typedef struct {
  char *word;
  char *translation;
} WordTranslation;

WordTranslation dictionary[] = {
  {"hello", "ni hao"},
  {"goodbye", "zai jian"},
  {"thank you", "xie xie"},
  {"yes", "shi"},
  {"no", "bu"},
};

int num_words_in_dictionary = sizeof(dictionary) / sizeof(WordTranslation);

char *translate_word(char *word) {
  for (int i = 0; i < num_words_in_dictionary; i++) {
    if (strcmp(word, dictionary[i].word) == 0) {
      return dictionary[i].translation;
    }
  }

  return NULL;
}

char *translate_sentence(char *sentence) {
  char *translated_sentence = malloc(strlen(sentence) + 1);
  char *word = strtok(sentence, " ");

  while (word != NULL) {
    char *translation = translate_word(word);

    if (translation != NULL) {
      strcat(translated_sentence, translation);
      strcat(translated_sentence, " ");
    } else {
      strcat(translated_sentence, word);
      strcat(translated_sentence, " ");
    }

    word = strtok(NULL, " ");
  }

  return translated_sentence;
}

int main() {
  char *sentence = "Hello, how are you?";
  char *translated_sentence = translate_sentence(sentence);

  printf("Original sentence: %s\n", sentence);
  printf("Translated sentence: %s\n", translated_sentence);

  free(translated_sentence);
  return 0;
}