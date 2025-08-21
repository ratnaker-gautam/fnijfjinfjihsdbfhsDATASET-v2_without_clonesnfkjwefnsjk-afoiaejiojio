//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALI_LANG_WORDS_MAX 1024

typedef struct AlienWord
{
    char *word;
    int meaning;
} AlienWord;

AlienWord alien_words[ALI_LANG_WORDS_MAX];

void alien_word_add(char *word, int meaning)
{
    int i = 0;
    for (; alien_words[i].word; i++)
    {
        if (strcmp(word, alien_words[i].word) == 0)
        {
            alien_words[i].meaning = meaning;
            return;
        }
    }

    // If no match, allocate a new slot
    alien_words[i].word = strdup(word);
    alien_words[i].meaning = meaning;
}

int alien_word_translate(char *word)
{
    int i = 0;
    for (; alien_words[i].word; i++)
    {
        if (strcmp(word, alien_words[i].word) == 0)
        {
            return alien_words[i].meaning;
        }
    }

    return -1; // Not found
}

int main()
{
    alien_word_add("Blorg", 10);
    alien_word_add("Zork", 20);
    alien_word_add("Quux", 30);

    int meaning = alien_word_translate("Blorg");
    printf("The meaning of Blorg is: %d\n", meaning);

    meaning = alien_word_translate("Zork");
    printf("The meaning of Zork is: %d\n", meaning);

    meaning = alien_word_translate("Quux");
    printf("The meaning of Quux is: %d\n", meaning);

    return 0;
}