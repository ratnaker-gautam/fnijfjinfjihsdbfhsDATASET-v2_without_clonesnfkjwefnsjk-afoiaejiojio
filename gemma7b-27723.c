//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word
{
    char word[MAX_WORDS];
    int frequency;
} Word;

Word words[MAX_WORDS];

void addWord(char *word)
{
    int i = 0;
    for (i = 0; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {}

    strcpy(words[i].word, word);
    words[i].frequency = 1;
}

void updateWordFrequency(char *word)
{
    int i = 0;
    for (i = 0; i < MAX_WORDS && words[i].word[0] != '\0'; i++)
    {
        if (strcmp(words[i].word, word) == 0)
        {
            words[i].frequency++;
            return;
        }
    }

    addWord(word);
}

int main()
{
    addWord("hello");
    addWord("world");
    addWord("hello");
    updateWordFrequency("hello");

    int i = 0;
    for (i = 0; i < MAX_WORDS && words[i].word[0] != '\0'; i++)
    {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}