//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int spam_detector(char *message)
{
    int flag = 0;

    // Check for common spam words
    char *words[] = {"spam", "free", "miracle", "lottery", "prize"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(message, words[i]) != NULL)
        {
            flag = 1;
            break;
        }
    }

    // Check for uppercase words
    for (int i = 0; i < strlen(message); i++)
    {
        if (isupper(message[i]))
        {
            flag = 1;
            break;
        }
    }

    // Check for exclamation marks
    if (strcspn(message, "!") > 1)
    {
        flag = 1;
    }

    // Check for repeated words
    char *words_dup[] = {"the", "a", "of", "to", "in"};
    for (int i = 0; i < 5; i++)
    {
        if (strstr(message, words_dup[i]) && strstr(message, words_dup[i]) != message)
        {
            flag = 1;
            break;
        }
    }

    // If flag is still 0, return 0
    return flag;
}

int main()
{
    char message[] = "You have won a prize! Free lottery tickets!";
    int spam_score = spam_detector(message);

    if (spam_score)
    {
        printf("Message flagged as spam.\n");
    }
    else
    {
        printf("Message not flagged as spam.\n");
    }

    return 0;
}