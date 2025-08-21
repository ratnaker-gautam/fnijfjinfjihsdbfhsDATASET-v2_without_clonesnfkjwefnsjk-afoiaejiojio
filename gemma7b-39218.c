//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_GUESSES 5

typedef struct Word
{
    char word[20];
    int guesses;
} Word;

void initializeWords(Word *words)
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        words[i].guesses = MAX_GUESSES;
        words[i].word[0] = '\0';
    }
}

void addWord(Word *words, char *word)
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].word[0] == '\0')
        {
            strcpy(words[i].word, word);
            return;
        }
    }

    printf("Error: No more words to add.\n");
}

void playGame(Word *words)
{
    srand(time(NULL));
    int randomIndex = rand() % MAX_WORDS;
    char *targetWord = words[randomIndex].word;

    printf("Target word: %s\n", targetWord);

    for (int i = 0; i < words[randomIndex].guesses; i++)
    {
        char guessWord[20];

        printf("Guess a word: ");
        scanf("%s", guessWord);

        if (strcmp(guessWord, targetWord) == 0)
        {
            printf("Congratulations! You won!\n");
            break;
        }
        else if (strcmp(guessWord, targetWord) > 0)
        {
            printf("Too high. Try again.\n");
        }
        else
        {
            printf("Too low. Try again.\n");
        }

        words[randomIndex].guesses--;
    }

    if (words[randomIndex].guesses == 0)
    {
        printf("Sorry, you lost. The target word was %s.\n", targetWord);
    }
}

int main()
{
    Word words[MAX_WORDS];
    initializeWords(words);

    char word[20];
    printf("Enter a word: ");
    scanf("%s", word);
    addWord(words, word);

    playGame(words);

    return 0;
}