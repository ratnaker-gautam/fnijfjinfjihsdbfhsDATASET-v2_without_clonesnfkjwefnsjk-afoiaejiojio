//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10

typedef struct Word
{
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords()
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        words[i].word = NULL;
        words[i].frequency = 0;
    }
}

void addWord(char *word)
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].word == NULL)
        {
            words[i].word = malloc(strlen(word) + 1);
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

    // If no space is available, allocate more memory
    // (This code is not included for brevity)
}

int main()
{
    initializeWords();

    // Get the input from the client
    char message[1024];
    printf("Enter your message: ");
    scanf("%s", message);

    // Split the message into words
    char *words_ptr = strtok(message, " ");

    // Add each word to the dictionary
    while (words_ptr)
    {
        addWord(words_ptr);
        words_ptr = strtok(NULL, " ");
    }

    // Check if the message contains any spam words
    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].frequency > 3)
        {
            printf("WARNING: Your message contains suspicious words.\n");
            return;
        }
    }

    // The message is safe, print it
    printf("Your message: %s\n", message);

    return 0;
}