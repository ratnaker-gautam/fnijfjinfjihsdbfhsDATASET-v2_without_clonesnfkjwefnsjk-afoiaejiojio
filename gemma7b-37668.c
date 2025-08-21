//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: genius
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 1000

typedef struct Word
{
    char word[20];
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords()
{
    int i;
    for (i = 0; i < MAX_WORDS; i++)
    {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }
}

void addWord(char *word)
{
    int i;
    for (i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].word[0] == '\0')
        {
            strcpy(words[i].word, word);
            words[i].frequency = 1;
            return;
        }
        else if (strcmp(words[i].word, word) == 0)
        {
            words[i].frequency++;
            return;
        }
    }

    // If no space found, allocate a new word
    initializeWords();
    addWord(word);
}

int main()
{
    char input[20];
    initializeWords();

    // Start timer
    time_t start = time(NULL);

    // Type as fast as you can
    printf("Type a word: ");
    scanf("%s", input);

    // Stop timer
    time_t end = time(NULL);

    // Add word to the list
    addWord(input);

    // Calculate time taken
    int timeTaken = (end - start) * 1000;

    // Print results
    printf("Time taken: %d ms\n", timeTaken);

    printf("Words typed: %d\n", words[0].frequency);

    return 0;
}