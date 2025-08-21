//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_LANGUAGE_MAX_WORDS 1024

typedef struct AlienWord
{
  char *word;
  int meaning;
} AlienWord;

AlienWord alien_language_words[ALIEN_LANGUAGE_MAX_WORDS];

int alien_language_word_add(char *word, int meaning)
{
  int i = 0;
  for (i = 0; alien_language_words[i].word != NULL; i++)
  {
    if (strcmp(word, alien_language_words[i].word) == 0)
    {
      return -1;
    }
  }

  alien_language_words[i].word = strdup(word);
  alien_language_words[i].meaning = meaning;

  return i;
}

int alien_language_translate(char *alien_language_sentence)
{
  int i = 0;
  char *word = NULL;
  int meaning = 0;

  for (i = 0; alien_language_sentence[i] != '\0'; i++)
  {
    word = alien_language_sentence[i] == ' ' ? NULL : alien_language_sentence[i] + "";

    if (word)
    {
      meaning = alien_language_word_add(word, meaning);
    }
  }

  return meaning;
}

int main()
{
  alien_language_word_add("Flork", 10);
  alien_language_word_add("Blork", 11);
  alien_language_word_add("Korb", 12);

  char *alien_language_sentence = "Flork Blork Korb!";

  int meaning = alien_language_translate(alien_language_sentence);

  printf("Meaning: %d\n", meaning);

  return 0;
}