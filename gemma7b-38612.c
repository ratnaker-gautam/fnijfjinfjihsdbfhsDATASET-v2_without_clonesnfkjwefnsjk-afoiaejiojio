//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <string.h>

int main()
{
    char message[1000];
    printf("Enter a message: ");
    fgets(message, 1000, stdin);

    // Spam Detection Algorithm

    // Step 1: Check for Commonly Used Spam Phrases
    char* spam_phrases[] = {"free", "lottery", "miracle", "miracle offer"};
    for (int i = 0; i < 4; i++)
    {
        if (strstr(message, spam_phrases[i]) != NULL)
        {
            printf("WARNING: Your message contains a common spam phrase!\n");
            return 1;
        }
    }

    // Step 2: Check for Overly Excited Words
    char* overly_excited_words[] = {"fantastic", "amazing", "incredible"};
    for (int i = 0; i < 3; i++)
    {
        if (strstr(message, overly_excited_words[i]) != NULL)
        {
            printf("WARNING: Your message contains an overly excited word!\n");
            return 1;
        }
    }

    // Step 3: Check for Poor Grammar
    if (message[0] == 'H' && message[1] == 'A' && message[2] == 'Y' && message[3] == '!' && message[4] == '.')
    {
        printf("WARNING: Your message has poor grammar!\n");
        return 1;
    }

    // Step 4: Check for Unsubstantiated Claims
    if (strstr(message, "you will") != NULL || strstr(message, "get rich") != NULL)
    {
        printf("WARNING: Your message contains unsubstantiated claims!\n");
        return 1;
    }

    // If no spam detected, print a message
    printf("Your message is clean!\n");

    return 0;
}