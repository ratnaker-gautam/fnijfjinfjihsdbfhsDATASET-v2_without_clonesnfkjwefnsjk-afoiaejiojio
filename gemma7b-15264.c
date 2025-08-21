//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

int main()
{
    char text[1000];
    char words[MAX_WORDS][20];
    int numWords = 0;
    int i, j, k, flag = 0;

    printf("Enter the text you want to analyze: ");
    scanf("%[^\n]%*c", text);

    // Tokenize the text and store the words in an array
    char *ptr = text;
    while (ptr)
    {
        char word[20];
        word[0] = '\0';
        ptr = strtok(ptr, " \t\n");
        if (ptr)
        {
            strcpy(words[numWords], ptr);
            numWords++;
        }
    }

    // Analyze the words for suspicious patterns
    for (i = 0; i < numWords; i++)
    {
        for (j = 0; j < MAX_WORDS; j++)
        {
            if (strcmp(words[i], words[j]) == 0)
            {
                flag = 1;
                break;
            }
        }
    }

    // Check if the text contains spam
    if (flag)
    {
        printf("WARNING: Your text contains spam.\n");
    }
    else
    {
        printf("Your text is clean. No spam detected.\n");
    }

    return 0;
}