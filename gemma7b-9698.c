//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024

int main()
{
    char str[MAX_STRING_LENGTH];
    int i, length, spam_score = 0;

    printf("Enter a string: ");
    fgets(str, MAX_STRING_LENGTH, stdin);

    length = strlen(str);

    // Check for common spam words
    char* spam_words[] = {"free", "lottery", "miracle", "prize"};
    for (i = 0; i < 4; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            spam_score++;
        }
    }

    // Check for exclamation marks
    if (strchr(str, '!') != NULL)
    {
        spam_score++;
    }

    // Check for capital letters
    if (strchr(str, 'A') != NULL)
    {
        spam_score++;
    }

    // Check for long words
    if (length > 50)
    {
        spam_score++;
    }

    // Check for multiple sentences
    if (strchr(str, '.') != NULL)
    {
        spam_score++;
    }

    // Print spam score
    printf("Spam score: %d", spam_score);

    return 0;
}