//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word
{
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void AnalyzeText(char *text)
{
    char *wordPtr = text;
    char word[20];
    int i = 0;

    // Tokenize the text
    while (wordPtr)
    {
        wordPtr = strchr(wordPtr, ' ');
        if (wordPtr)
        {
            *wordPtr = '\0';
            strcpy(word, wordPtr - text);
            AddWord(word);
        }
    }
}

void AddWord(char *word)
{
    int i = 0;

    // Check if the word already exists
    for (i = 0; i < MAX_WORDS; i++)
    {
        if (strcmp(words[i].word, word) == 0)
        {
            words[i].frequency++;
            return;
        }
    }

    // If the word does not exist, add it to the list
    words[i].word = malloc(strlen(word) + 1);
    strcpy(words[i].word, word);
    words[i].frequency = 1;
}

void DetectSpam(void)
{
    int i = 0;
    char *spamWords[] = {"free", "lottery", "miracle", "prize", "miracle"};

    for (i = 0; i < MAX_WORDS; i++)
    {
        // Check if the word is in the list of spam words
        for (int j = 0; j < 5; j++)
        {
            if (strcmp(words[i].word, spamWords[j]) == 0)
            {
                // The word is spam, flag the email as spam
                printf("Email flagged as spam\n");
                return;
            }
        }
    }

    // The email is not spam, flag it as not spam
    printf("Email flagged as not spam\n");
}

int main()
{
    AnalyzeText("You won a lottery! Free prize! Click here to claim your prize.");
    DetectSpam();

    return 0;
}