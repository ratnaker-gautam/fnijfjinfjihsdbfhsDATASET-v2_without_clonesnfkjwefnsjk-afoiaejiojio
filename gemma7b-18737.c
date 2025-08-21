//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1000];
    scanf("Enter a message: ", str);

    // Check for common spam words
    char *spam_words[] = {"free", "lottery", "miracle", "prize", "offer"};
    int i = 0;
    for (i = 0; i < 5; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            printf("Message contains spam words.\n");
            break;
        }
    }

    // Check for excessive punctuation
    int punctuation_count = 0;
    char *punc_chars = ",.?!";
    for (i = 0; str[i] != '\0'; i++)
    {
        if (strchr(punc_chars, str[i]) != NULL)
        {
            punctuation_count++;
        }
    }

    if (punctuation_count > 10)
    {
        printf("Message contains excessive punctuation.\n");
    }

    // Check for capitalization inconsistencies
    int cap_count = 0;
    char prev_letter = '\0';
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            if (prev_letter >= 'a' && prev_letter <= 'z')
            {
                cap_count++;
            }
            prev_letter = str[i];
        }
    }

    if (cap_count > 3)
    {
        printf("Message contains inconsistent capitalization.\n");
    }

    // If no spam words, excessive punctuation, or capitalization inconsistencies are found, print "Not spam."
    if (i == 5 && punctuation_count <= 10 && cap_count <= 3)
    {
        printf("Not spam.\n");
    }

    return 0;
}