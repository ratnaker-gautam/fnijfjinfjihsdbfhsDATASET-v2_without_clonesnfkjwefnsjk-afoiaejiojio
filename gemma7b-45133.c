//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <string.h>

int main()
{
    char message[1000];

    printf("Enter a message: ");
    fgets(message, 1000, stdin);

    // Check if the message contains common spam words
    char* spam_words[] = {"free", "lottery", "miracle", "herbal", "miracle"};
    int i = 0;
    for (i = 0; i < 5; i++)
    {
        if (strstr(message, spam_words[i]) != NULL)
        {
            printf("Warning: Your message contains spam words!\n");
            return 1;
        }
    }

    // Check if the message has too many exclamation marks
    int num_exclamation_marks = 0;
    char* ptr = message;
    while (*ptr)
    {
        if (*ptr == '!')
        {
            num_exclamation_marks++;
        }
        ptr++;
    }
    if (num_exclamation_marks > 5)
    {
        printf("Warning: Your message has too many exclamation marks!\n");
        return 1;
    }

    // Check if the message is too long
    if (strlen(message) > 500)
    {
        printf("Warning: Your message is too long!\n");
        return 1;
    }

    // If all checks are complete, the message is probably not spam
    printf("Your message is safe.\n");
    return 0;
}