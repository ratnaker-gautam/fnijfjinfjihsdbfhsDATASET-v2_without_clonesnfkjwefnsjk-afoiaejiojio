//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1024];
    printf("Enter a message: ");
    fgets(str, 1024, stdin);

    int score = spam_detector(str);

    if (score >= 5)
    {
        printf("Message flagged as spam! Score: %d", score);
    }
    else
    {
        printf("Message is not spam. Score: %d", score);
    }

    return 0;
}

int spam_detector(char *str)
{
    int score = 0;

    // Check for common spam words
    char *words[] = {"spam", "free", "lottery", "miracle", "miracle"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(str, words[i]) != NULL)
        {
            score++;
        }
    }

    // Check for exclamation marks
    if (strchr(str, '!') != NULL)
    {
        score++;
    }

    // Check for capital letters
    if (strchr(str, 'A') != NULL)
    {
        score++;
    }

    // Check for repeated words
    char *words_dup[] = {"the", "the", "a", "a", "of"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(str, words_dup[i]) != NULL)
        {
            score++;
        }
    }

    return score;
}