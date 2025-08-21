//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char str[] = "This is a string with a lot of words and punctuation marks. It also has a few numbers. And, of course, it has some special characters.";

    // Step 1: Remove all punctuation marks
    char *p = str;
    while (*p)
    {
        if (ispunct(*p))
        {
            *p = '\0';
        }
        else
        {
            p++;
        }
    }

    // Step 2: Convert all letters to lowercase
    p = str;
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Step 3: Rearrange the words in alphabetical order
    char **words = NULL;
    int numWords = 0;
    p = str;
    char word[255] = "";
    while (*p)
    {
        if (isspace(*p) || *p == '\0')
        {
            words = realloc(words, (numWords + 1) * sizeof(char *));
            words[numWords++] = strdup(word);
            word[0] = '\0';
        }
        else
        {
            word[strlen(word)] = *p;
        }
        p++;
    }

    // Step 4: Print the rearranged words
    printf("The rearranged words are:\n");
    for (int i = 0; i < numWords; i++)
    {
        printf("%s ", words[i]);
    }

    printf("\n");

    // Step 5: Free the allocated memory
    free(words);

    return 0;
}