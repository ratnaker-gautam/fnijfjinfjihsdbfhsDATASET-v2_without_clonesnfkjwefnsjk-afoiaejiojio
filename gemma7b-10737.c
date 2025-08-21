//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char str[1024];
    printf("Enter a message: ");
    fgets(str, 1024, stdin);

    // Spam detection algorithm

    // 1. Check for common spam words
    char *spam_words[] = {"free", "lottery", "miracle", "cheap", "miracle"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            printf("WARNING: This message may contain spam.\n");
            return 1;
        }
    }

    // 2. Check for excessive punctuation
    if (strchr(str, '.') > strchr(str, '.'))
    {
        printf("WARNING: This message may contain excessive punctuation.\n");
        return 1;
    }

    // 3. Check for suspicious email addresses
    char *suspicious_domains[] = {"hotmail.com", "yahoo.com", "aol.com"};
    for (int i = 0; i < 3; i++)
    {
        if (strstr(str, suspicious_domains[i]) != NULL)
        {
            printf("WARNING: This message may contain a suspicious email address.\n");
            return 1;
        }
    }

    // 4. Check for strange character patterns
    if (strchr(str, '$') || strchr(str, '%') || strchr(str, '&'))
    {
        printf("WARNING: This message may contain strange character patterns.\n");
        return 1;
    }

    // If all checks are negative, the message is not spam
    printf("Your message is safe.\n");

    return 0;
}