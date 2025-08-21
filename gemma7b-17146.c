//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1000];
    scanf("Enter the text: ", str);

    // Create a spam detection algorithm based on the following rules:
    // 1. If the text contains the word "spam", it is spam.
    // 2. If the text contains a list of common spam words, it is spam.
    // 3. If the text contains a lot of exclamation marks or question marks, it is spam.
    // 4. If the text is too short or too long, it is spam.

    int is_spam = 0;

    if (strstr(str, "spam") != NULL)
    {
        is_spam = 1;
    }

    char *spam_words[] = {"free", "lottery", "miracle", "prize"};

    for (int i = 0; i < 4; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            is_spam = 1;
        }
    }

    if (str[0] == '!' || str[0] == '?')
    {
        is_spam = 1;
    }

    if (strlen(str) < 50 || strlen(str) > 1000)
    {
        is_spam = 1;
    }

    if (is_spam)
    {
        printf("The text is spam.\n");
    }
    else
    {
        printf("The text is not spam.\n");
    }

    return 0;
}