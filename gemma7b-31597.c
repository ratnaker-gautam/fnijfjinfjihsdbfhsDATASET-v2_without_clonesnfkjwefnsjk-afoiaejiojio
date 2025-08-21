//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define ALIEN_LANG_MAX_WORDS 10
#define ALIEN_LANG_MAX_ syllables 5

typedef struct AlienWord {
  char alien_word[ALIEN_LANG_MAX_WORDS];
  int num_syllables;
} AlienWord;

AlienWord alien_words[ALIEN_LANG_MAX_WORDS];

void alien_word_init() {
  for (int i = 0; i < ALIEN_LANG_MAX_WORDS; i++) {
    alien_words[i].num_syllables = 0;
  }
}

void alien_word_add(char *word) {
  for (int i = 0; i < ALIEN_LANG_MAX_WORDS; i++) {
    if (alien_words[i].num_syllables == 0) {
      strcpy(alien_words[i].alien_word, word);
      alien_words[i].num_syllables = alien_word_count_syllables(word);
      return;
    }
  }

  printf("Error: Alien word list full.\n");
}

int alien_word_count_syllables(char *word) {
  int num_syllables = 0;
  for (int i = 0; word[i] != '\0'; i++) {
    switch (word[i]) {
      case 'a':
      case 'e':
      case 'i':
      case 'o':
      case 'u':
        num_syllables++;
        break;
    }
  }

  return num_syllables;
}

int main() {
  alien_word_init();

  alien_word_add("Blorg");
  alien_word_add("Zork");
  alien_word_add("Moo");

  for (int i = 0; i < ALIEN_LANG_MAX_WORDS; i++) {
    printf("%s has %d syllables.\n", alien_words[i].alien_word, alien_words[i].num_syllables);
  }

  return 0;
}