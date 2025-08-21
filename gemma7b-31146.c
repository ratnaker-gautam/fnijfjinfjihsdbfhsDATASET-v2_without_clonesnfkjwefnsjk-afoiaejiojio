//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: visionary
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 1000

typedef struct Word
{
    char word[MAX_WORDS];
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords()
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }
}

void addWord(char *word)
{
    for (int i = 0; words[i].word[0] != '\0'; i++)
    {
        if (strcmp(word, words[i].word) == 0)
        {
            words[i].frequency++;
            return;
        }
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.frequency = 1;
    words[MAX_WORDS - 1] = newWord;
}

int main()
{
    initializeWords();

    char input[MAX_WORDS];
    printf("Enter a word: ");
    scanf("%s", input);

    addWord(input);

    printf("Word frequency: %d", words[0].frequency);

    return 0;
}