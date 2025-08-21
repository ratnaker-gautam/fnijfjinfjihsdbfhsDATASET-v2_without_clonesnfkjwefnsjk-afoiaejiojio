//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: invasive
#include <stdio.h>
#include <string.h>

char *detectSpam(char *str)
{
    char *ptr = str;
    char word[20];

    while (ptr)
    {
        // Extract words from the text
        word[0] = '\0';
        while (ptr && *ptr && !isalnum(*ptr))
        {
            ptr++;
        }
        strncpy(word, ptr, 20);

        // Check if the word is a spam word
        if (strcmp(word, "spam") == 0)
        {
            return str;
        }

        // Move to the next word
        while (*ptr && isalnum(*ptr))
        {
            ptr++;
        }
    }

    return NULL;
}

int main()
{
    char *str = "This email contains spam, hello world!";

    char *spam = detectSpam(str);

    if (spam)
    {
        printf("Spam detected: %s\n", spam);
    }
    else
    {
        printf("No spam detected\n");
    }

    return 0;
}