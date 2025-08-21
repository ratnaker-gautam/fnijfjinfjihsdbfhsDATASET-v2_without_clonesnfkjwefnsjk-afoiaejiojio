//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS 1024

typedef struct AlienWord
{
    char alienWord[MAX_WORDS];
    int translation;
} AlienWord;

AlienWord alienWords[MAX_WORDS];

void translateAlienWord(char *alienWord)
{
    int i = 0;
    for (i = 0; alienWord[i] != '\0'; i++)
    {
        switch (alienWord[i])
        {
            case 'a':
                alienWords[i].translation = 1;
                break;
            case 'b':
                alienWords[i].translation = 2;
                break;
            case 'c':
                alienWords[i].translation = 3;
                break;
            case 'd':
                alienWords[i].translation = 4;
                break;
            case 'e':
                alienWords[i].translation = 5;
                break;
            default:
                alienWords[i].translation = -1;
                break;
        }
    }
}

int main()
{
    char alienWord[MAX_WORDS];

    printf("Enter an alien word: ");
    fgets(alienWord, MAX_WORDS, stdin);

    translateAlienWord(alienWord);

    printf("Translation: ");
    for (int i = 0; alienWords[i].alienWord[0] != '\0'; i++)
    {
        printf("%d ", alienWords[i].translation);
    }

    printf("\n");

    return 0;
}