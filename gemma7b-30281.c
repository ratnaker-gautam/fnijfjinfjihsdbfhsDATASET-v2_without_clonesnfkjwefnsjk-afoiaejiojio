//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 255

typedef struct WordEntry
{
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordEntry;

WordEntry wordList[MAX_WORDS];

void insertWord(char *word)
{
    WordEntry *newWord = NULL;

    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (wordList[i].word == NULL)
        {
            newWord = &wordList[i];
            break;
        }
    }

    if (newWord != NULL)
    {
        strcpy(newWord->word, word);
        newWord->frequency = 1;
    }
}

void incrementWord(char *word)
{
    WordEntry *wordEntry = NULL;

    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (strcmp(wordList[i].word, word) == 0)
        {
            wordEntry = &wordList[i];
            break;
        }
    }

    if (wordEntry != NULL)
    {
        wordEntry->frequency++;
    }
}

void printWordFrequency(void)
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (wordList[i].word != NULL)
        {
            printf("%s: %d\n", wordList[i].word, wordList[i].frequency);
        }
    }
}

int main()
{
    insertWord("apple");
    insertWord("banana");
    insertWord("orange");
    incrementWord("apple");
    incrementWord("banana");
    printWordFrequency();

    return 0;
}