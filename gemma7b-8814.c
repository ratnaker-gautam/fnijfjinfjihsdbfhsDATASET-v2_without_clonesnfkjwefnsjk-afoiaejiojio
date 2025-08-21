//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: secure
#include <stdio.h>
#include <string.h>

void AnalyzeText(char *text)
{
    int wordCount = 0;
    char *word = NULL;

    // Tokenize the text
    word = strtok(text, " ");
    while (word)
    {
        wordCount++;
        word = strtok(NULL, " ");
    }

    // Calculate the word-to-sentence ratio
    int sentenceCount = 0;
    char *sentence = strtok(text, ".") + 1;
    while (sentence)
    {
        sentenceCount++;
        sentence = strtok(NULL, ".") + 1;
    }

    // Check if the word count is abnormally high
    if (wordCount > 200)
    {
        printf("Word count is abnormally high.\n");
    }

    // Check if the word-to-sentence ratio is abnormally high
    if (wordCount / sentenceCount > 2)
    {
        printf("Word-to-sentence ratio is abnormally high.\n");
    }

    // Check for common spam words
    char *spamWords[] = {"free", "lottery", "miracle", "prize", "discount"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, spamWords[i]) != NULL)
        {
            printf("Spam words detected.\n");
        }
    }
}

int main()
{
    char text[] = "You have won a lottery! Free prize! Click here to claim your prize.";
    AnalyzeText(text);

    return 0;
}