//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1000];

    printf("Enter text: ");
    fgets(str, 1000, stdin);

    // Spam detection algorithm
    int isSpam = 0;

    // Check for common spam words
    char *words[] = {"lottery", "miracle", "free", "prize", "miracle"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(str, words[i]) != NULL)
        {
            isSpam = 1;
        }
    }

    // Check for exclamation marks
    if (strchr(str, '!') != NULL)
    {
        isSpam = 1;
    }

    // Check for capitalization
    if (strchr(str, 'A') != NULL)
    {
        isSpam = 1;
    }

    // Check for strange characters
    if (strchr(str, '$') != NULL)
    {
        isSpam = 1;
    }

    // Check for excessive punctuation
    if (strchr(str, '.') != NULL)
    {
        isSpam = 1;
    }

    // Check for emotional appeals
    if (strstr(str, "you") != NULL)
    {
        isSpam = 1;
    }

    // Check for poor grammar
    if (strstr(str, "grammar") != NULL)
    {
        isSpam = 1;
    }

    // Print results
    if (isSpam == 1)
    {
        printf("Spam detected!");
    }
    else
    {
        printf("Not spam.");
    }

    return 0;
}