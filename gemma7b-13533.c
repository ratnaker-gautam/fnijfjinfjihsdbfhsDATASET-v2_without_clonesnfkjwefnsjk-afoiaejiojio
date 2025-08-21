//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char str[1000];
    printf("Enter text: ");
    fgets(str, 1000, stdin);

    int spam_score = 0;

    // Check for common spam words
    char *spam_words[] = {"free", "lottery", "miracle", "prize", "miracle"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            spam_score++;
        }
    }

    // Check for grammatical errors
    char *grammar_errors[] = {"grammar", "syntax", "error", "mistake"};
    for (int i = 0; i < 4; i++)
    {
        if (strstr(str, grammar_errors[i]) != NULL)
        {
            spam_score++;
        }
    }

    // Check for exclamation marks
    if (strchr(str, '!') != NULL)
    {
        spam_score++;
    }

    // Check for excessive punctuation
    if (strchr(str, '.') != NULL)
    {
        spam_score++;
    }

    // Check for unusual character combinations
    if (strchr(str, '$') && strchr(str, '%') && strchr(str, '^'))
    {
        spam_score++;
    }

    // Calculate spam score
    int final_score = spam_score;

    // Display spam score
    printf("Spam score: %d\n", final_score);

    return 0;
}