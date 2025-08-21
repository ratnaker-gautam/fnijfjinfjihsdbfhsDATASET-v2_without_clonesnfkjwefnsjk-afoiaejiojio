//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>

#define ALIEN_LANG_MAX_WORDS 10

typedef struct AlienWord
{
    char *word;
    int translation;
} AlienWord;

AlienWord alienWords[ALIEN_LANG_MAX_WORDS];

void translateAlienLang(char *alienPhrase)
{
    int i = 0;
    char *word = alienPhrase;
    AlienWord *aw = alienWords;

    for (; i < ALIEN_LANG_MAX_WORDS && aw->word != NULL; i++, aw++)
    {
        if (strcmp(word, aw->word) == 0)
        {
            printf("%d ", aw->translation);
            break;
        }
    }

    if (aw->word == NULL)
    {
        printf("Translation not found.\n");
    }
}

int main()
{
    alienWords[0].word = "Zork";
    alienWords[0].translation = 10;

    alienWords[1].word = "Moo";
    alienWords[1].translation = 20;

    alienWords[2].word = "Buzz";
    alienWords[2].translation = 30;

    char *alienPhrase = "Zork Moo Buzz";

    translateAlienLang(alienPhrase);

    return 0;
}